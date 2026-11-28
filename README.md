# BeSMART AC EVO2 — pure-Python Tuya mobile API client

Interop client for the **BeSMART A/C EVO2** app (`com.besmartac.besmart`, a Tuya OEM
app) hitting `a1.tuyaeu.com`, to read your **own** account's devices from Home Assistant.
Everything below was reverse-engineered from the stock app and **validated against the
live Tuya servers**.

## The protocol (all verified)

Every request to `https://<dc>/api.json` (dc = `a1.tuyaeu.com` for EU):

1. **Per-request content key** (AES-128):
   `enc_key = HMAC_SHA256(key=requestId, msg=HMAC_KEY).hexdigest()[:16]`
   (requestId is a cleartext param, so the server re-derives it — no handshake.)
2. **Body encryption**: `ct = AES-128-GCM(enc_key, iv=12 random bytes, body_json)` (+16-byte tag)
   `postData = base64(iv + ct)`
3. **Signature**: `sign = HMAC_SHA256(HMAC_KEY, canonical)` where the canonical is the
   sorted `key=value||…` string with `postData` replaced by `swap(md5(postData))`.
   (`swap(s) = s[8:16]+s[0:8]+s[24:32]+s[16:24]`.)
4. **Response**: `{"t","sign","result"}` where `result` is `base64(iv+ct)` decrypted with
   the SAME `enc_key` (requestId-derived). AES-128-GCM.

`HMAC_KEY` (fixed per app build):
`com.besmartac.besmart_<CERT upper-colon hex>_snfjurmnnd5jenqcrueuuffw9vx8vrud_<appSecret>`
— captured directly from the native HMAC call; reproduces real signatures bit-for-bit.

## Login flow (validated)

    token.get  (smartlife.m.user.username.token.get v2.0)
      body {"countryCode","isUid":false,"username"} -> {pbKey, publicKey, exponent, token}
    password.login (smartlife.m.user.email.password.login v3.0)
      passwd = RSA_PKCS1v15(pbKey, md5(password).hexlower).hex()
      body {"countryCode","email","ifencrypt":1,"options":"{\"group\": 1,\"mfaCode\": \"\"}","passwd","token"}
      -> session (sid) on success

`token.get` returns a real key/token live; the login structure is confirmed (a fake
password yields `USER_PASSWD_WRONG`, i.e. the server decrypted+parsed it correctly).

## Files
- `besmart_tuya_sign.py` — signer core (canonical + HMAC key + sign). Self-test passes.
- `besmart_client.py`    — encrypted client: `token.get`, `email_password_login`.
- `secrets.env`          — captured appId/appSecret/HMAC key (LOCAL ONLY, gitignored).
- `SOLVED.md` / `FINDINGS.md` — the reverse-engineering trail.

## Usage
    source .venv/bin/activate      # needs: cryptography
    source secrets.env
    python3 besmart_client.py token            # pre-login probe (no password)
    BESMART_PASSWORD='…' python3 besmart_client.py login   # you run this; pw via env only

Credentials: `BESMART_PASSWORD` is read from the environment and never written to disk
or logs. Run the authenticated `login` yourself.

## Status
Signer + encrypted transport + token.get + login: **solved & validated**. Next: the
post-login device-listing API (needs a logged-in `sid`).
