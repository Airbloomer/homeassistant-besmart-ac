#!/usr/bin/env python3
"""Exhaustive channel-key attack using the LOGIN RESPONSE fields (login_full.json),
especially `ecode` (16 chars = AES-128 key length). Fetches a fresh authenticated
response and tries many key derivations / modes against it."""
import json, base64, hashlib, hmac, itertools, binascii
from cryptography.hazmat.primitives.ciphers.aead import AESGCM, AESCCM
from cryptography.hazmat.primitives.ciphers import Cipher, algorithms, modes
from besmart_client import BeSmartClient
from besmart_tuya_sign import load_key_from_env

HMAC_KEY = load_key_from_env()

def fresh_auth():
    d = json.load(open("login_full.json"))["result"]
    c = BeSmartClient(sid=d["sid"])
    # try a couple of endpoints; return the first that gives an encrypted result
    for api, ver in [("tuya.m.location.list", "1.0"),
                     ("smartlife.m.my.group.device.list", "1.0")]:
        parsed, st, rid = c.call(api, ver, {})
        if isinstance(parsed, dict) and isinstance(parsed.get("result"), str):
            raw = base64.b64decode(parsed["result"])
            return api, raw, rid, d
    raise SystemExit("no encrypted auth response obtained: " + json.dumps(parsed)[:300])

def h(*parts):  # concat bytes
    return b"".join(p.encode() if isinstance(p, str) else p for p in parts)

def key_candidates(d, rid):
    ecode = d["ecode"]; sid = d["sid"]; uid = d["uid"]; cuid = d["extras"]["cuid"]
    chkey = "5f12583e"
    appsec = "8cdsnemef83ar8pya5vqsjgnujqeqqms"
    base_strs = {
        "ecode": ecode, "sid": sid, "uid": uid, "cuid": cuid, "chkey": chkey,
        "rid": rid, "appsec": appsec,
        "ecode+chkey": ecode + chkey, "chkey+ecode": chkey + ecode,
        "ecode+sid": ecode + sid, "sid+ecode": sid + ecode,
        "ecode+rid": ecode + rid, "rid+ecode": rid + ecode,
        "ecode+uid": ecode + uid,
    }
    cands = set()
    def add(b):
        if not isinstance(b, (bytes, bytearray)): return
        b = bytes(b)
        for L in (16, 32):
            if len(b) >= L: cands.add(b[:L])
        if len(b) in (16, 24, 32): cands.add(b)
    # raw ascii
    for s in base_strs.values():
        add(s.encode())
    # md5 hex (32 ascii) and md5 raw (16), sha256 hex[:16]/[:32] and raw
    for name, s in base_strs.items():
        add(hashlib.md5(s.encode()).hexdigest().encode())          # 32 ascii
        add(hashlib.md5(s.encode()).hexdigest()[:16].encode())     # 16 ascii
        add(hashlib.md5(s.encode()).digest())                      # 16 raw
        add(hashlib.sha256(s.encode()).hexdigest()[:16].encode())
        add(hashlib.sha256(s.encode()).hexdigest()[:32].encode())
        add(hashlib.sha256(s.encode()).digest())
    # HMAC(key, msg) both orderings over pairs, like the request-key scheme
    msgs = {"ecode": ecode, "rid": rid, "sid": sid, "chkey": chkey, "HMAC_KEY": HMAC_KEY}
    keys = {"ecode": ecode, "rid": rid, "sid": sid, "chkey": chkey, "HMAC_KEY": HMAC_KEY, "appsec": appsec}
    for (kn, kv), (mn, mv) in itertools.product(keys.items(), msgs.items()):
        kb = kv.encode() if isinstance(kv, str) else kv
        mb = mv.encode() if isinstance(mv, str) else mv
        digest = hmac.new(kb, mb, hashlib.sha256).hexdigest()
        add(digest[:16].encode()); add(digest[:32].encode())
        add(hmac.new(kb, mb, hashlib.sha256).digest())
    # ecode bytes XOR chkey repeated (some tuya builds xor)
    eb = ecode.encode(); cb = (chkey*4).encode()[:16]
    add(bytes(a ^ b for a, b in zip(eb, cb)))
    return cands

def try_decrypt(key, raw):
    results = []
    # layout A: iv(12)+ct+tag  GCM
    try:
        pt = AESGCM(key).decrypt(raw[:12], raw[12:], None)
        results.append(("GCM iv12", pt));
    except Exception: pass
    # layout B: iv(16)+ct  CBC (no tag)
    try:
        c = Cipher(algorithms.AES(key), modes.CBC(raw[:16])).decryptor()
        pt = c.update(raw[16:]) + c.finalize()
        if pt[-1] <= 16 and all(x == pt[-1] for x in pt[-pt[-1]:]):
            results.append(("CBC iv16", pt[:-pt[-1]]))
    except Exception: pass
    # layout C: ECB whole
    try:
        c = Cipher(algorithms.AES(key), modes.ECB()).decryptor()
        pt = c.update(raw) + c.finalize()
        results.append(("ECB", pt))
    except Exception: pass
    # layout D: GCM with iv at END (tuya sometimes nonce-last) - ct = raw[:-28], iv=raw[-28:-16]?
    return results

def looks_json(pt):
    try:
        s = pt.decode("utf-8")
        return s.strip()[:1] in "{[" and any(m in s for m in ("devId","gwId","localKey","result","list","groupId","name","productKey","dpName"))
    except Exception:
        return False

def main():
    api, raw, rid, d = fresh_auth()
    print(f"api={api} rawlen={len(raw)} rid={rid}")
    cands = key_candidates(d, rid)
    print(f"testing {len(cands)} keys x layouts ...")
    for key in cands:
        for mode, pt in try_decrypt(key, raw):
            if looks_json(pt):
                print("\n*** HIT ***", mode, "keyhex:", key.hex(), "keyascii:", key)
                print(pt.decode("utf-8","replace")[:800]); return
    print("no hit.")

if __name__ == "__main__":
    main()
