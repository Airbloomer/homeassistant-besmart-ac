# Reverse-engineering notes

Everything needed to **use** the integration is in [`PROTOCOL.md`](PROTOCOL.md).
This document is a trail-of-breadcrumbs for anyone who wants to re-verify, port to a
newer app build, or extend the constants.

## Static extraction (jadx + apktool)

- APK signing cert SHA-256 → `keystore/signing_cert.der` (committed) → `openssl
  x509 -inform DER -fingerprint -sha256 -noout`.
- `com/thingclips/sample/BuildConfig.smali` →
  - `THING_SMART_APPKEY = 4g9cxgc5xuvyrnwpt58k`
  - `THING_SMART_SECRET = 8cdsnemef83ar8pya5vqsjgnujqeqqms`
  - `THING_SMART_TTID = besmartacbesmart`
- `com/smart/app/ThingNGConfig.smali` → `base_version = odm/v6.9.0`.
- `com/thingclips/sdk/network/ThingApiSignManager` — the signer; port in
  `sign.py::build_canonical`.
- `com/thingclips/sdk/network/ThingNetworkSecurity` — the JNI bridge entry point,
  takes `(appSecret, appId)` in the SDK-v6 build (SDK-v7 takes a third arg).

## Dynamic capture (Frida)

The missing piece after static extraction is `derivedKey0`. It is populated by
native code on `JNI_OnLoad`, then consumed when the HMAC key is assembled on each
signed request. Easiest capture:

```
frida -U -f com.besmartac.besmart -l hook_sign_plus.js
```

Where `hook_sign_plus.js` hooks the mbedtls HMAC call inside
`libthing_security.so` and logs `(key, canonical, digest)` for every signed
request. Trigger it by opening the app to the login screen (no account needed) —
the pre-login `token.get` call is enough. The `key` argument prints as the fully
assembled 183-byte string; the 3rd underscore-segment is `derivedKey0`.

## Validation

`src/besmart_ac/sign.py::self_test` runs the built-in canonical/sign pairs captured
from the live app and compares bit-for-bit. `src/besmart_ac/cloud.py::BeSmartCloud`
runs `token.get` end-to-end on the live `a1.tuyaeu.com` endpoint — if the response
decrypts and returns real `pbKey`/`publicKey`/`token` fields, the whole channel
works.

## Why not use the Tuya IoT Platform?

For the standard Tuya Smart / Smart Life apps, HA's built-in "Tuya" integration
works because those apps' credentials are registered in Tuya's public IoT Platform
and the user can create a Cloud Project linked to the app. The BeSmart A/C Evo2
app is a private OEM build: its `clientId` is not registered in the IoT Platform's
customer-app catalog, so the Cloud Project linking flow refuses it. This project
exists to bridge that gap.
