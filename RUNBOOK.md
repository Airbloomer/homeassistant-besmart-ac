# BeSMART AC EVO2 Tuya signer — emulator capture runbook (this Mac, Apple M4)

Goal: finish a pure-Python signer for Tuya mobile REST calls to a1.tuyaeu.com as
the BeSMART AC EVO2 app, for Home-Assistant interop with the user's OWN account.

## Algorithm (static RE, done & verified)
    sign = lowercase_hex( HMAC_SHA256( KEY, canonical_string ) )
    KEY  = "com.besmartac.besmart" + "_" + certHashHex + "_" + derivedKey0 + "_" + appSecret
    certHashHex = 8d2be5d28040a323e0b05e7d7db57d2611bc58cbb5518b4d191057caa9d6dc6c   (verified w/ openssl)
canonical builder + postData swap: ported in besmart_tuya_sign.py (matches ThingApiSignManager.java).

Runtime-only inputs (captured on the emulator): appId, appSecret, derivedKey0 — OR
just the fully assembled KEY, dumped straight from the native HMAC call.

## Environment (installed in this session)
- JDK: /opt/homebrew/opt/openjdk@17 (brew formula, no sudo)
- Android SDK: ~/Library/Android/sdk  (platform-tools, emulator, android-34, system-images;android-34;google_apis;arm64-v8a)
- frida (host): .venv/ (frida 17.28.0, `frida-tools`)
- frida-server (arm64 Android): tools/frida-server
- `source env.sh` sets JAVA_HOME / ANDROID_SDK_ROOT / PATH for every shell.

Why google_apis (not Play) image: it is rootable (`adb root`), required to run
frida-server against the stock, un-re-signed APK (re-signing would change the
cert hash baked into KEY).

## Steps
1. source env.sh
2. avdmanager create avd -n besmart -k "system-images;android-34;google_apis;arm64-v8a" -d pixel_6
3. emulator -avd besmart -no-window -no-audio -no-boot-anim -gpu swiftshader_indirect &
   adb wait-for-device ; wait for sys.boot_completed=1
4. Verify + install APK:
   - APK must verify to certHashHex 8d2be5d2… (genuine Tuya-signed build) BEFORE trusting captures.
   - adb install besmart.apk
5. adb root ; adb push tools/frida-server /data/local/tmp/ ; chmod 755 ; run as root in background.
6. frida -U -f com.besmartac.besmart -l hook_sign_plus.js
   - Open app to the LOGIN screen (no account needed) to trigger the signed
     pre-login request thing.m.user.username.token.get.
   - Collect: [HMACKEY] (full key + canonical + digest), [RKC] (appId, derivedKey0),
     [APPINFO] (appId/appSecret), [SIGN] (canonical,sign).
7. Wire KEY into besmart_tuya_sign.py; confirm HMAC reproduces [SIGN]; if using the
   component path instead, run validate.py to pin the layout.
8. Port login flow from captured [PARAMS] of token.get + login (field shapes, versions,
   and whether responses are encrypted — confirm from capture, do not assume).

## Safety notes
- User's Tuya credentials are NOT entered into the app/Play by Claude; capture needs none.
  They are only ever env vars for the finished client, run by the user.
- APK is obtained by the user (trusted-source split) and cert-verified before use.
