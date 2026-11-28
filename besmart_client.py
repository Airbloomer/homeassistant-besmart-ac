#!/usr/bin/env python3
"""
BeSMART AC EVO2 — Tuya mobile API client (encrypted channel), pure Python.

Request construction (all verified against the running app):
  requestId = uuid4
  enc_key   = HMAC_SHA256(key=requestId, msg=HMAC_KEY).hexdigest()[:16]   # AES-128 key (ASCII)
  iv        = 12 random bytes
  ct        = AES-128-GCM(enc_key, iv, body_json)      # ciphertext + 16-byte tag
  postData  = base64(iv + ct)                          # the wire body
  sign      = HMAC_SHA256(HMAC_KEY, canonical(params)) # canonical uses postData=swap(md5(wire))

The server re-derives enc_key from the cleartext requestId, so nothing extra is transmitted.
HMAC_KEY comes from the environment (secrets.env).
"""
from __future__ import annotations

import base64
import hashlib
import hmac
import json
import os
import time
import urllib.parse
import urllib.request
import urllib.error
import uuid

from cryptography.hazmat.primitives.ciphers.aead import AESGCM

from besmart_tuya_sign import build_canonical, hmac_sign, load_key_from_env

APP_ID = os.environ.get("BESMART_APP_ID", "4g9cxgc5xuvyrnwpt58k")
DEFAULT_DC = "a1.tuyaeu.com"
# Observed device/session constants (deviceId can be any stable 44-hex; chKey observed per session)
DEVICE_ID = os.environ.get("BESMART_DEVICE_ID", "8534c8ec0ed0bf30a71c6c351348fd3010f22e1f7b3a")
CH_KEY = os.environ.get("BESMART_CHKEY", "5f12583e")


def enc_key_for(request_id: str, hmac_key: bytes) -> bytes:
    return hmac.new(request_id.encode(), hmac_key, hashlib.sha256).hexdigest()[:16].encode()


def encrypt_body(body_obj, request_id: str, hmac_key: bytes) -> str:
    body = json.dumps(body_obj, separators=(",", ":")).encode()
    key = enc_key_for(request_id, hmac_key)
    iv = os.urandom(12)
    ct = AESGCM(key).encrypt(iv, body, None)
    return base64.b64encode(iv + ct).decode()


def decrypt_body(wire_b64: str, request_id: str, hmac_key: bytes) -> bytes:
    raw = base64.b64decode(wire_b64)
    iv, ct = raw[:12], raw[12:]
    key = enc_key_for(request_id, hmac_key)
    return AESGCM(key).decrypt(iv, ct, None)


class BeSmartClient:
    def __init__(self, hmac_key: bytes = None, dc: str = DEFAULT_DC, lang: str = "en_US",
                 sid: str = None, ecode: str = None):
        self.key = hmac_key if hmac_key is not None else load_key_from_env()
        self.dc = dc
        self.lang = lang
        self.sid = sid or os.environ.get("BESMART_SID")
        # Post-login, the ENCRYPTED-CHANNEL body key appends the session `ecode`
        # as a 5th segment to the HMAC key (the request SIGNATURE still uses the
        # plain HMAC key). Discovered 2026-11-27; unlocks authenticated responses.
        self.ecode = ecode or os.environ.get("BESMART_ECODE")

    @property
    def body_key(self) -> bytes:
        """Key used to AES-GCM encrypt/decrypt the request & response body.
        Authenticated (sid+ecode) calls rekey with `_<ecode>` appended."""
        if self.sid and self.ecode:
            return self.key + b"_" + self.ecode.encode()
        return self.key

    def call(self, api: str, version: str, body_obj: dict, *, et: str = "3",
             ch_key: str = CH_KEY, extra: dict = None, timeout: int = 20):
        request_id = str(uuid.uuid4())
        params = {
            "a": api, "v": version, "clientId": APP_ID, "os": "Android",
            "lang": self.lang, "appVersion": "3.0.0", "deviceId": DEVICE_ID,
            "ttid": "sdk_international@" + APP_ID,
            "time": str(int(time.time())), "requestId": request_id,
        }
        if et is not None:
            params["et"] = et
        if ch_key:
            params["chKey"] = ch_key
        if self.sid:
            params["sid"] = self.sid
        if extra:
            params.update(extra)
        bkey = self.body_key
        wire = encrypt_body(body_obj, request_id, bkey)
        params["postData"] = wire
        params["sign"] = hmac_sign(build_canonical(params), self.key)  # sign: plain key

        query = {k: v for k, v in params.items() if k != "postData"}
        url = f"https://{self.dc}/api.json?" + urllib.parse.urlencode(query)
        data = urllib.parse.urlencode({"postData": wire}).encode()
        req = urllib.request.Request(url, data=data, method="POST", headers={
            "User-Agent": "TY-UA=appVersion/3.0.0/platform/Android",
            "Content-Type": "application/x-www-form-urlencoded",
        })
        try:
            with urllib.request.urlopen(req, timeout=timeout) as r:
                raw = r.read().decode("utf-8", "replace")
                status = r.status
        except urllib.error.HTTPError as e:
            raw, status = e.read().decode("utf-8", "replace"), e.code
        except Exception as e:
            return {"_transport_error": repr(e)}, None, request_id
        try:
            parsed = json.loads(raw)
        except Exception:
            parsed = raw
        return parsed, status, request_id

    def call_dec(self, api: str, version: str, body_obj: dict = None, **kw):
        """call() + decrypt the encrypted `result` with the body key. Returns dict."""
        parsed, status, rid = self.call(api, version, body_obj or {}, **kw)
        if isinstance(parsed, dict) and isinstance(parsed.get("result"), str):
            try:
                return json.loads(decrypt_body(parsed["result"], rid, self.body_key))
            except Exception:
                return parsed
        return parsed

    def homes(self):
        """List homes/locations. Each has a `groupId` used as `gid` for devices."""
        return self.call_dec("tuya.m.location.list", "1.0")

    def devices(self, gid):
        """List devices in a home group (gid = a home's groupId). Includes localKey."""
        return self.call_dec("tuya.m.my.group.device.list", "1.0", {}, extra={"gid": str(gid)})

    def username_token_get(self, username: str, country_code: str = "39"):
        return self.call("smartlife.m.user.username.token.get", "2.0",
                         {"countryCode": country_code, "isUid": False, "username": username})

    def email_password_login(self, email: str, password: str, country_code: str = "39",
                             passwd_mode: str = "md5"):
        """Full login: token.get -> RSA-encrypt password -> password.login.

        passwd_mode selects the RSA plaintext (default 'md5', the Tuya convention):
          'md5' -> rsa(pubkey, md5(password).hexlower)
          'raw' -> rsa(pubkey, password)
        Returns the decrypted login result dict (contains sid on success).
        """
        tok, st, tok_rid = self.username_token_get(email, country_code)
        if not (isinstance(tok, dict) and tok.get("result")):
            return {"_stage": "token.get", "response": tok, "http": st}, st, tok_rid
        dec = json.loads(decrypt_body(tok["result"], tok_rid, self.key))
        if not dec.get("success"):
            return {"_stage": "token.get", "response": dec, "http": st}, st, tok_rid
        r = dec["result"]
        pub_der = base64.b64decode(r["pbKey"])
        from cryptography.hazmat.primitives.asymmetric import padding
        from cryptography.hazmat.primitives.serialization import load_der_public_key
        pub = load_der_public_key(pub_der)
        payload = (hashlib.md5(password.encode()).hexdigest() if passwd_mode == "md5"
                   else password).encode()
        passwd = pub.encrypt(payload, padding.PKCS1v15()).hex()
        body = {
            "countryCode": country_code, "email": email, "ifencrypt": 1,
            "options": '{"group": 1,"mfaCode": ""}',
            "passwd": passwd, "token": r["token"],
        }
        return self.call("smartlife.m.user.email.password.login", "3.0", body)


def _decrypt(parsed, rid, key):
    if isinstance(parsed, dict) and isinstance(parsed.get("result"), str):
        try:
            return json.loads(decrypt_body(parsed["result"], rid, key))
        except Exception:
            return parsed
    return parsed


if __name__ == "__main__":
    import sys
    cmd = sys.argv[1] if len(sys.argv) > 1 else "token"
    c = BeSmartClient()
    email = os.environ.get("BESMART_EMAIL", "besmart@grimaldiresidence.com")
    cc = os.environ.get("BESMART_COUNTRY_CODE", "39")
    if cmd == "token":
        parsed, status, rid = c.username_token_get(email, cc)
        print("HTTP", status, "requestId", rid)
        print(json.dumps(_decrypt(parsed, rid, c.key), indent=2)[:1500])
    elif cmd == "login":
        pw = os.environ.get("BESMART_PASSWORD")
        if not pw:
            sys.exit("Set BESMART_PASSWORD in the environment to log in (it is never stored).")
        parsed, status, rid = c.email_password_login(email, pw, cc)
        dec = _decrypt(parsed, rid, c.key)
        with open("login_full.json", "w") as f:
            json.dump(dec, f, indent=2)
        os.chmod("login_full.json", 0o600)
        print("HTTP", status, "requestId", rid)
        print("Full decrypted login response written to login_full.json")
        # print field names only (no values) so nothing sensitive hits the terminal
        if isinstance(dec, dict) and isinstance(dec.get("result"), dict):
            print("result fields:", sorted(dec["result"].keys()))
    elif cmd == "devices":
        # Authenticated inventory from the saved session (sid + ecode). No password.
        sess = json.load(open("login_full.json"))["result"]
        ac = BeSmartClient(sid=sess["sid"], ecode=sess["ecode"])
        homes = ac.homes().get("result", [])
        out = {"homes": []}
        for home in homes:
            gid = home.get("groupId")
            devs = ac.devices(gid).get("result", [])
            clean = [{"name": d.get("name"), "devId": d.get("devId"),
                      "localKey": d.get("localKey"), "productId": d.get("productId"),
                      "category": d.get("category"), "uuid": d.get("uuid"),
                      "mac": d.get("mac"), "wan_ip": d.get("ip"),
                      "pv": d.get("moduleMap", {}).get("wifi", {}).get("pv"),
                      "online": d.get("moduleMap", {}).get("wifi", {}).get("isOnline"),
                      "dps": d.get("dps")} for d in devs]
            out["homes"].append({"name": home.get("name"), "gid": gid, "devices": clean})
        with open("devices.json", "w") as f:
            json.dump(out, f, indent=2, ensure_ascii=False)
        os.chmod("devices.json", 0o600)
        n = sum(len(h["devices"]) for h in out["homes"])
        print(f"{n} device(s) across {len(out['homes'])} home(s) -> devices.json")
        for h in out["homes"]:
            for d in h["devices"]:
                print(f"  [{h['name']}] {d['name']}: devId={d['devId']} "
                      f"localKey={d['localKey']!r} pv={d['pv']} online={d['online']}")
    else:
        sys.exit("usage: besmart_client.py [token|login|devices]")
