# BeSMART AC EVO2 — FULLY SOLVED (pure Python, no emulator)

Interop client for the BeSMART A/C EVO2 app (`com.besmartac.besmart`, a Tuya OEM app on
`a1.tuyaeu.com`) so Home Assistant can read/control the owner's OWN account devices.
Everything below is validated against the live Tuya servers. No emulator/Frida is required
at runtime — the original native capture was only needed to recover the static HMAC key.

## 1. Request signer  ✅
    sign = lowercase_hex( HMAC_SHA256( HMAC_KEY, canonical ) )
    HMAC_KEY = "com.besmartac.besmart"
         + "_" + "8D:2B:E5:D2:80:40:A3:23:E0:B0:5E:7D:7D:B5:7D:26:11:BC:58:CB:B5:51:8B:4D:19:10:57:CA:A9:D6:DC:6C"
         + "_" + "snfjurmnnd5jenqcrueuuffw9vx8vrud"   # derivedKey0, raw 32-char ASCII (NOT hex-decoded)
         + "_" + <appSecret>                          # in secrets.env, not committed
    appId = 4g9cxgc5xuvyrnwpt58k
- canonical = whitelisted params sorted by key, joined `k=v||k=v`, with `postData`
  replaced by `swap(md5_hex(wireBody))`, swap(s)=s[8:16]+s[0:8]+s[24:32]+s[16:24].
- cert hash is UPPER-case colon-separated; postData md5 is hex. (besmart_tuya_sign.py
  self-test reproduces two real signatures bit-for-bit.)

## 2. Encrypted channel (et=3)  ✅
    body_json -> AES-128-GCM(enc_key, iv=12 rand, json)  -> wire = base64(iv + ct + tag)
    enc_key   = HMAC_SHA256(key=requestId, msg=BODY_KEY).hexdigest()[:16]   (ASCII, 16 bytes)
- `chKey=5f12583e` is a REQUIRED constant param (not a key). `et=3` mandatory.
- The server re-derives enc_key from the cleartext requestId, so nothing extra is sent.
- Responses decrypt with the SAME enc_key (same requestId, same BODY_KEY).

### The BODY_KEY, pre- vs post-login  ← the final piece
- Pre-login (token.get / password.login): **BODY_KEY = HMAC_KEY** (the plain key above).
- Post-login (any call carrying `sid`): **BODY_KEY = HMAC_KEY + "_" + ecode**, where
  `ecode` is the 16-char field from the login response (`result.ecode`), appended as a
  5th underscore segment. The request SIGNATURE always uses the plain HMAC_KEY.
- Tell that cracked it: signing correctly but encrypting the authed body with the plain
  key makes the server return an AES-GCM response whose tag verifies to the ecode-key and
  whose plaintext is `{"errorCode":"DECODE_ERROR"}` — i.e. sign OK, body-decrypt failed
  server-side. Appending `_ecode` to the body key then returns real data.

## 3. Login  ✅
    a=smartlife.m.user.username.token.get   v=2.0   -> {pbKey, token, ...}
    passwd = RSA_PKCS1v15(pbKey, md5(password).hexlower).hex()
    a=smartlife.m.user.email.password.login v=3.0   (body also carries `token`)
    -> result: sid (56), ecode (16), uid, domain{...}, extras{cuid,...}

## 4. Device listing  ✅
    a=tuya.m.location.list          v=1.0                  -> homes; each has groupId
    a=tuya.m.my.group.device.list   v=1.0  &gid=<groupId>  -> devices (gid is a QUERY param)
      (smartlife.m.my.group.device.list v1.0 and tuya.m.my.group.device.list v2.0 also work)
- Each device yields: name, devId, **localKey**, productId, category, uuid, mac, ip (WAN),
  moduleMap.wifi.pv, and the full `dps` state map.

## Usage
    # one-time login (password only in env, never stored):
    BESMART_PASSWORD='…' python3 besmart_client.py login     # -> login_full.json (sid, ecode)
    # thereafter, no password — session reused from login_full.json:
    python3 besmart_client.py devices                        # -> devices.json (localKeys)
Both token/devices load HMAC_KEY from secrets.env. login_full.json & devices.json are
local-only (600, gitignored) — they hold the session and localKeys.

## Next: LAN control (recommended)
Devices are Tuya protocol pv 2.2 (use tinytuya ver=3.3). The cloud returns the WAN IP, so
run `tinytuya scan` on the LAN to map each devId to its 192.168.x.x, then drive with
devId+localKey via tinytuya/LocalTuya. The cloud channel above remains as a fallback for
cloud-only data. (The emulator/Frida path and hook_*/test_chkey* scripts are now obsolete.)
