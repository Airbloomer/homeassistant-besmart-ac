#!/usr/bin/env python3
"""Test candidate AES keys (hex or ascii, 16/32 bytes) against a FRESH authenticated
response ciphertext. The channel key will decrypt it. Reads candidates from argv or
a file (one per line), or captured from a hook log via --keylog."""
import sys, os, json, base64, re, binascii
from cryptography.hazmat.primitives.ciphers.aead import AESGCM
from besmart_client import BeSmartClient

def fresh_auth_ct():
    d = json.load(open("login_full.json"))["result"]
    c = BeSmartClient(sid=d["sid"])
    parsed, st, rid = c.call("tuya.m.location.list", "1.0", {})
    raw = base64.b64decode(parsed["result"])
    return raw[:12], raw[12:], rid

def candidate_keys(tokens):
    out = set()
    for t in tokens:
        t = t.strip()
        if not t:
            continue
        out.add(t.encode())                    # ascii as-is (16/32)
        if re.fullmatch(r"[0-9a-fA-F]+", t):
            try:
                b = binascii.unhexlify(t)
                out.add(b)                     # hex-decoded
                out.add(b[:16]); out.add(b[:32])
            except Exception:
                pass
        out.add(t[:16].encode()); out.add(t[:32].encode())
    return {k for k in out if len(k) in (16, 32)}

def main():
    toks = []
    args = sys.argv[1:]
    if args and args[0] == "--keylog":
        log = open(args[1]).read()
        # grab hex= and ascii= values from KEYSPEC/GCMKEY lines
        toks += re.findall(r"(?:hex|key)=([0-9a-f]{32,64})", log)
        toks += re.findall(r"ascii=([ -~]{16,32})", log)
        toks += re.findall(r"-> ([0-9A-Za-z]{16,32})", log)
    else:
        toks += args
    iv, ct, rid = fresh_auth_ct()
    print(f"auth response: iv={iv.hex()} ctlen={len(ct)} rid={rid}")
    keys = candidate_keys(toks)
    print(f"testing {len(keys)} candidate keys...")
    for k in keys:
        try:
            pt = AESGCM(k).decrypt(iv, ct, None)
            print("\n*** CHANNEL KEY FOUND ***")
            print("key:", k, "hex:", k.hex())
            print("plaintext:", pt.decode("utf-8", "replace")[:500])
            return
        except Exception:
            pass
    print("no candidate decrypted the authenticated response.")

if __name__ == "__main__":
    main()
