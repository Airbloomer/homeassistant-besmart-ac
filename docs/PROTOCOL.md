# BeSmart A/C Evo2 — protocol reference

The BeSmart A/C app (`com.besmartac.besmart` v3.0.0) is a reskin of the Tuya
ThingClips SDK v6.9 ODM build. Every request to `https://<dc>/api.json` goes through
the same three-step pipeline: AES-GCM-encrypted body, canonical-string signature, and
a chKey tag constant.

Everything below is verified against the live Tuya servers; two independent
`(canonical, sign)` pairs captured from the real app reproduce bit-for-bit through
[`src/besmart_ac/sign.py`](../src/besmart_ac/sign.py).

## 1. The HMAC key

```
HMAC_KEY = package
         + "_" + certFingerprint          # SHA-256 of signing cert, UPPER-case, colon-separated
         + "_" + derivedKey0              # 32-char ASCII, RAW (not hex-decoded)
         + "_" + appSecret
```

For this app:

| segment | value |
|---------|-------|
| package | `com.besmartac.besmart` |
| cert fingerprint | `8D:2B:E5:D2:80:40:A3:23:E0:B0:5E:7D:7D:B5:7D:26:11:BC:58:CB:B5:51:8B:4D:19:10:57:CA:A9:D6:DC:6C` |
| derivedKey0 | `snfjurmnnd5jenqcrueuuffw9vx8vrud` |
| appSecret | `8cdsnemef83ar8pya5vqsjgnujqeqqms` |

`derivedKey0` was the hard part to recover — it isn't in the APK resources or smali
BuildConfig. It is loaded from a bitmap-encoded blob (`t_s.bmp` resource stream)
inside `libthing_security.so` at JNI init. The easiest recovery path is a Frida
hook on the native HMAC call that logs its `key` argument; see
[`docs/RE-NOTES.md`](RE-NOTES.md) for the capture scripts.

## 2. The canonical string (what you sign)

Port of `com.thingclips.sdk.network.ThingApiSignManager.generateSignatureSdk`.

1. Take the request-param map (`a`, `v`, `clientId`, `time`, `requestId`, `postData`,
   `sign`, …). Drop `sign` and any param not in the **whitelist**:
   `{a, v, lat, lon, lang, deviceId, appVersion, ttid, isH5, h5Token, os, clientId,
   postData, time, requestId, et, n4h5, sid, chKey, sp}`.
2. Drop keys whose value is empty.
3. For `postData`, replace the value with `swap(md5_hex(body))`, where `body` is the
   exact `postData` wire string (base64 ciphertext — not the plaintext), and
   `swap(s) = s[8:16] + s[0:8] + s[24:32] + s[16:24]`.
4. Sort the remaining keys alphabetically.
5. Join as `k=v` entries with `||` as separator.

Then: `sign = lowercase_hex(HMAC_SHA256(HMAC_KEY, canonical))`.

## 3. The encrypted channel (`et=3`)

```
requestId = uuid4()                                                   # cleartext param
enc_key   = HMAC_SHA256(key=requestId, msg=BODY_KEY).hexdigest()[:16]  # 16 ASCII bytes
iv        = random 12 bytes
ct        = AES-128-GCM(enc_key, iv, body_json)                       # ciphertext + 16-byte tag
postData  = base64(iv + ct)                                           # the wire body
```

The response comes back as `{"t": …, "sign": …, "result": "<base64>"}` where `result`
is `base64(iv + ct + tag)` encrypted with the **same** `enc_key` (because the server
re-derives it from the cleartext `requestId`).

`chKey=5f12583e` is a required query parameter — the server treats it as an app tag,
not an actual key. `et=3` selects the AES-GCM envelope.

## 4. Pre- vs. post-login body key

```
BODY_KEY = HMAC_KEY                                     # pre-login (token.get, login)
BODY_KEY = HMAC_KEY + "_" + ecode                       # post-login (any call with sid)
```

`ecode` is a 16-character field in the `email.password.login` response; it must be
appended as a fifth underscore segment on every authenticated encryption and
decryption. The **signature** always uses the plain `HMAC_KEY` — only the AES key
changes. If you sign with the plain key but encrypt the authed body with it too, the
server returns an AES-GCM blob whose tag verifies to the ecode-key and whose
plaintext is `{"errorCode":"DECODE_ERROR"}` — a very distinctive diagnostic.

## 5. Login

```
a=smartlife.m.user.username.token.get   v=2.0
body = {"countryCode", "isUid": false, "username"}
-> {pbKey, publicKey, exponent, token}

passwd = RSA_PKCS1v15(pbKey_DER, md5(password).hexlower).hex()
a=smartlife.m.user.email.password.login v=3.0
body = {"countryCode", "email", "ifencrypt": 1, "options": "{\"group\":1,\"mfaCode\":\"\"}", "passwd", "token"}
-> result: {sid, ecode, uid, domain, extras.cuid, ...}
```

## 6. Device listing

```
a=tuya.m.location.list          v=1.0                   -> homes; each has groupId
a=tuya.m.my.group.device.list   v=1.0  &gid=<groupId>   -> devices (gid is a QUERY param)
```

Each device includes `name`, `devId`, `localKey`, `productId`, `category`, `uuid`,
`mac`, `ip` (WAN, not LAN), `moduleMap.wifi.pv` (`2.2` on current firmware) and the
full `dps` state map.

## 7. Local control (after cloud discovery)

Devices are Tuya protocol 3.3 (= `pv 2.2`). With `devId` + `localKey` + LAN IP you
can read and write every `dps` key directly over TCP 6668, no cloud involved. See
[`src/besmart_ac/lan.py`](../src/besmart_ac/lan.py), which is a thin wrapper around
[`tinytuya`](https://github.com/jasonacox/tinytuya).

The cloud returns the A/C's WAN IP — not useful for LAN control. Broadcast-scan the
local network with `tinytuya.deviceScan()` (UDP ports 6666/6667) to map each `devId`
to its LAN address.

## 8. Known data points (AC)

For this device family (pv 2.2):

| dp | type | meaning |
|----|------|---------|
| 1 | bool | power |
| 2 | int | target temperature °C |
| 3 | int | current ambient (half-degrees in °F mode) |
| 4 | enum | mode: `hot`, `cold`, `wet`, `wind`, `auto` |
| 5 | enum | fan speed: `auto`, `low`, `mid`, `high` |
| 8 | bool | eco / quiet |
| 19 | enum | unit: `c` or `f` |
| 23 | int | min setpoint |
| 24 | int | max setpoint |
| 117 | enum | vertical swing position (`ud_00`, `ud_01`, …) |
| 118 | enum | horizontal swing position (`lr_00`, `lr_01`, …) |
| 100+ | — | OEM extensions (filter alerts, sleep curves, child lock, etc.) |
