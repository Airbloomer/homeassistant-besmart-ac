"""BeSmart A/C Evo2 — Tuya mobile API cloud client (encrypted channel).

Per-request flow (see docs/PROTOCOL.md):
    requestId = uuid4
    enc_key   = HMAC_SHA256(key=requestId, msg=BODY_KEY).hexdigest()[:16]   # AES-128
    iv        = 12 random bytes
    ct        = AES-128-GCM(enc_key, iv, body_json)                         # +16-byte tag
    postData  = base64(iv + ct)
    sign      = HMAC_SHA256(HMAC_KEY, canonical(params))                    # plain HMAC_KEY

BODY_KEY = HMAC_KEY pre-login; HMAC_KEY + "_" + ecode post-login.
The signature always uses the plain HMAC_KEY.
"""
from __future__ import annotations

import base64
import dataclasses
import hashlib
import hmac
import json
import os
import time
import urllib.error
import urllib.parse
import urllib.request
import uuid
from typing import Any, Dict, List, Optional

from cryptography.hazmat.primitives.asymmetric import padding
from cryptography.hazmat.primitives.ciphers.aead import AESGCM
from cryptography.hazmat.primitives.serialization import load_der_public_key

from .const import (
    APP_ID, APP_VERSION, CH_KEY, DEFAULT_COUNTRY, DEFAULT_DC, DEFAULT_LANG, TTID_TEMPLATE,
)
from .exceptions import APIError, AuthError, NetworkError
from .sign import assemble_key, build_canonical, hmac_sign

# A stable 44-char deviceId; the exact value is not validated by the server.
DEFAULT_DEVICE_ID = "8534c8ec0ed0bf30a71c6c351348fd3010f22e1f7b3a"


@dataclasses.dataclass
class Session:
    """Logged-in session state, minimum needed to make authenticated calls.

    Both `sid` and `ecode` are returned by the login response; store them
    together, never the password. `ecode` is required for post-login body
    encryption (not for the request signature).
    """
    sid: str
    ecode: str
    uid: str
    email: str

    @classmethod
    def from_login(cls, result: Dict[str, Any]) -> "Session":
        return cls(
            sid=result["sid"],
            ecode=result["ecode"],
            uid=result.get("uid", ""),
            email=result.get("email", ""),
        )

    def to_dict(self) -> Dict[str, str]:
        return dataclasses.asdict(self)


@dataclasses.dataclass
class Device:
    """One cloud-enumerated device (an AC)."""
    name: str
    dev_id: str
    local_key: str
    product_id: str
    category: str
    uuid: str
    mac: str
    wan_ip: str
    protocol_version: str       # "2.2" for this family
    online: bool
    dps: Dict[str, Any]

    @classmethod
    def from_cloud(cls, raw: Dict[str, Any]) -> "Device":
        wifi = (raw.get("moduleMap") or {}).get("wifi") or {}
        return cls(
            name=raw.get("name", ""),
            dev_id=raw["devId"],
            local_key=raw["localKey"],
            product_id=raw.get("productId", ""),
            category=raw.get("category", ""),
            uuid=raw.get("uuid", ""),
            mac=raw.get("mac", ""),
            wan_ip=raw.get("ip", ""),
            protocol_version=str(wifi.get("pv") or ""),
            online=bool(wifi.get("isOnline")),
            dps=dict(raw.get("dps") or {}),
        )


class BeSmartCloud:
    """Pure-Python Tuya mobile client as the BeSmart A/C Evo2 app.

    Typical use:
        c = BeSmartCloud()
        sess = c.login("user@example.com", "password")
        c.session = sess
        devices = c.devices()
    """

    def __init__(self,
                 hmac_key: Optional[bytes] = None,
                 dc: str = DEFAULT_DC,
                 lang: str = DEFAULT_LANG,
                 session: Optional[Session] = None,
                 device_id: str = DEFAULT_DEVICE_ID):
        self.key = hmac_key if hmac_key is not None else assemble_key()
        self.dc = dc
        self.lang = lang
        self.session = session
        self.device_id = device_id

    # ----- transport -------------------------------------------------------

    @property
    def body_key(self) -> bytes:
        """AES-GCM key for request & response bodies (pre- vs post-login)."""
        if self.session is not None:
            return self.key + b"_" + self.session.ecode.encode()
        return self.key

    @staticmethod
    def _enc_key_for(request_id: str, body_key: bytes) -> bytes:
        return hmac.new(request_id.encode(), body_key, hashlib.sha256).hexdigest()[:16].encode()

    def _encrypt(self, body_obj: Dict[str, Any], request_id: str) -> str:
        body = json.dumps(body_obj, separators=(",", ":")).encode()
        key = self._enc_key_for(request_id, self.body_key)
        iv = os.urandom(12)
        ct = AESGCM(key).encrypt(iv, body, None)
        return base64.b64encode(iv + ct).decode()

    def _decrypt(self, wire_b64: str, request_id: str,
                 body_key: Optional[bytes] = None) -> bytes:
        raw = base64.b64decode(wire_b64)
        iv, ct = raw[:12], raw[12:]
        key = self._enc_key_for(request_id, body_key if body_key is not None else self.body_key)
        return AESGCM(key).decrypt(iv, ct, None)

    def call(self, api: str, version: str, body_obj: Optional[Dict[str, Any]] = None,
             *, extra: Optional[Dict[str, str]] = None, timeout: int = 20) -> Dict[str, Any]:
        """Make one encrypted API call; return the decoded result dict.

        Raises NetworkError on transport failures and APIError on a non-success body.
        """
        request_id = str(uuid.uuid4())
        params: Dict[str, str] = {
            "a": api, "v": version, "clientId": APP_ID, "os": "Android",
            "lang": self.lang, "appVersion": APP_VERSION, "deviceId": self.device_id,
            "ttid": TTID_TEMPLATE, "time": str(int(time.time())), "requestId": request_id,
            "et": "3", "chKey": CH_KEY,
        }
        if self.session is not None:
            params["sid"] = self.session.sid
        if extra:
            params.update(extra)

        wire = self._encrypt(body_obj or {}, request_id)
        params["postData"] = wire
        params["sign"] = hmac_sign(build_canonical(params), self.key)

        query = {k: v for k, v in params.items() if k != "postData"}
        url = f"https://{self.dc}/api.json?" + urllib.parse.urlencode(query)
        data = urllib.parse.urlencode({"postData": wire}).encode()
        req = urllib.request.Request(url, data=data, method="POST", headers={
            "User-Agent": f"TY-UA=appVersion/{APP_VERSION}/platform/Android",
            "Content-Type": "application/x-www-form-urlencoded",
        })
        try:
            with urllib.request.urlopen(req, timeout=timeout) as r:
                raw = r.read().decode("utf-8", "replace")
                status = r.status
        except urllib.error.HTTPError as e:
            raw, status = e.read().decode("utf-8", "replace"), e.code
        except (urllib.error.URLError, TimeoutError) as e:
            raise NetworkError(f"transport failure: {e!r}") from e

        if status != 200:
            raise NetworkError(f"HTTP {status}: {raw[:200]}")

        parsed = json.loads(raw)
        return self._parse_response(parsed, request_id)

    def _parse_response(self, parsed: Dict[str, Any], request_id: str) -> Dict[str, Any]:
        """Decrypt the `result` field if present; unwrap success/error."""
        result = parsed.get("result")
        if isinstance(result, str):
            # encrypted body
            try:
                decoded = json.loads(self._decrypt(result, request_id))
            except Exception as e:
                raise NetworkError(f"failed to decrypt response: {e!r}") from e
            if not decoded.get("success"):
                raise APIError(decoded.get("errorCode", "UNKNOWN"),
                               decoded.get("errorMsg", json.dumps(decoded)))
            return decoded.get("result", {})
        # plaintext error (pre-sign-check failure, etc.)
        if not parsed.get("success"):
            raise APIError(parsed.get("errorCode", "UNKNOWN"),
                           parsed.get("errorMsg", json.dumps(parsed)))
        return parsed.get("result", {})

    # ----- auth ------------------------------------------------------------

    def login(self, email: str, password: str,
              country_code: str = DEFAULT_COUNTRY) -> Session:
        """Full login: token.get -> RSA-encrypt password -> password.login."""
        try:
            tok = self.call("smartlife.m.user.username.token.get", "2.0",
                            {"countryCode": country_code, "isUid": False, "username": email})
        except APIError as e:
            raise AuthError(f"token.get failed: {e}") from e

        pub = load_der_public_key(base64.b64decode(tok["pbKey"]))
        payload = hashlib.md5(password.encode()).hexdigest().encode()
        encrypted_pw = pub.encrypt(payload, padding.PKCS1v15()).hex()

        try:
            result = self.call("smartlife.m.user.email.password.login", "3.0", {
                "countryCode": country_code, "email": email, "ifencrypt": 1,
                "options": '{"group": 1,"mfaCode": ""}',
                "passwd": encrypted_pw, "token": tok["token"],
            })
        except APIError as e:
            raise AuthError(f"login failed: {e}") from e

        sess = Session.from_login(result)
        self.session = sess
        return sess

    # ----- device enumeration ---------------------------------------------

    def homes(self) -> List[Dict[str, Any]]:
        """List homes/locations; each has a `groupId` used as `gid` for devices()."""
        return self.call("tuya.m.location.list", "1.0") or []

    def group_devices(self, group_id: Any) -> List[Dict[str, Any]]:
        return self.call("tuya.m.my.group.device.list", "1.0", {},
                         extra={"gid": str(group_id)}) or []

    def devices(self) -> List[Device]:
        """Enumerate every device in every home, as `Device` dataclasses."""
        out: List[Device] = []
        for home in self.homes():
            gid = home.get("groupId")
            if gid is None:
                continue
            for raw in self.group_devices(gid):
                out.append(Device.from_cloud(raw))
        return out
