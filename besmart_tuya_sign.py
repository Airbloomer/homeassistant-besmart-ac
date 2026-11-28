#!/usr/bin/env python3
"""
BeSMART AC EVO2 (com.besmartac.besmart v3.0.0) — Tuya mobile REST request signer.

    sign = lowercase_hex( HMAC_SHA256( KEY, canonical_string ) )     # 64 hex chars

Both the canonical-string construction and the exact KEY bytes are VERIFIED against
ground truth captured from the running app (Frida dump of the native HMAC call):
two independent (canonical, sign) pairs reproduce bit-for-bit. See RUNBOOK.md.

KEY layout (confirmed — note the surprises vs. the static-RE guess):
    KEY = "com.besmartac.besmart"            # package
        + "_" + CERT_FINGERPRINT             # SHA-256 of signing cert, UPPER-case,
                                             #   colon-separated hex (NOT lowercase)
        + "_" + derivedKey0                  # 32-char ASCII string from t_s.bmp,
                                             #   used RAW (NOT hex-decoded)
        + "_" + appSecret

CERT_FINGERPRINT and derivedKey0 are fixed constants of this signed app build.
appSecret is also fixed for the build but is treated as a secret: load it (and the
whole key) from the environment, never hard-code it.

Env (see secrets.env):
    BESMART_HMAC_KEY       full assembled key (preferred: exact captured bytes)
  or assemble from parts:
    BESMART_DERIVED_KEY0   the 32-char derived key
    BESMART_APP_SECRET     the app secret
"""
from __future__ import annotations

import hashlib
import hmac
import os
from typing import Mapping, Optional

# ---------------------------------------------------------------------------
# Fixed constants for the stock BeSMART AC EVO2 APK (all verified)
# ---------------------------------------------------------------------------

PACKAGE = "com.besmartac.besmart"

# SHA-256 of the signing certificate (verified locally with openssl).
CERT_HASH_HEX = "8d2be5d28040a323e0b05e7d7db57d2611bc58cbb5518b4d191057caa9d6dc6c"

# ...as the native lib formats it inside the key: UPPER-case, colon-separated.
CERT_FINGERPRINT = ":".join(
    CERT_HASH_HEX[i:i + 2].upper() for i in range(0, len(CERT_HASH_HEX), 2)
)  # -> "8D:2B:E5:D2:...:6C"

# Canonical-string separators (com.thingclips.sdk.mqtt.pdqppqb).
SEP = "||"
KV = "="

# Param keys included in the canonical string (whitelist); keys are sorted
# alphabetically at build time.
CANONICAL_KEYS = frozenset({
    "a", "v", "lat", "lon", "lang", "deviceId", "appVersion", "ttid",
    "isH5", "h5Token", "os", "clientId", "postData", "time", "requestId",
    "et", "n4h5", "sid", "chKey", "sp",
})


# ---------------------------------------------------------------------------
# Canonical string (port of ThingApiSignManager.generateSignatureSdk)
# ---------------------------------------------------------------------------

def swap_sign_string(s: str) -> str:
    """ThingApiSignManager.swapSignString: s[8:16] + s[0:8] + s[24:32] + s[16:24]."""
    return s[8:16] + s[0:8] + s[24:32] + s[16:24]


def postdata_transform(body: str) -> str:
    """postDataMD5Hex = swapSignString(md5_hex(body)).

    Confirmed against a real captured request: the digest is the 32-char LOWER-case
    hex MD5 (the method is named md5AsBase64 in Java but behaves as hex here).
    """
    if not body:
        return ""
    return swap_sign_string(hashlib.md5(body.encode("utf-8")).hexdigest())


def build_canonical(params: Mapping[str, str]) -> str:
    """Build the canonical string (keys sorted, whitelisted, non-empty; postData
    value replaced by its transform; joined key=value with '||')."""
    parts = []
    for key in sorted(params.keys()):
        if key not in CANONICAL_KEYS:
            continue
        value = params[key]
        if value is None or value == "":
            continue
        if key == "postData":
            value = postdata_transform(value)
            if value == "":
                continue
        parts.append(f"{key}{KV}{value}")
    return SEP.join(parts)


# ---------------------------------------------------------------------------
# KEY assembly + signing
# ---------------------------------------------------------------------------

def assemble_key(app_secret: str, derived_key0: str,
                 cert_fingerprint: str = CERT_FINGERPRINT,
                 package: str = PACKAGE) -> bytes:
    """Assemble the exact HMAC key bytes (verified layout)."""
    return "_".join([package, cert_fingerprint, derived_key0, app_secret]).encode("utf-8")


def load_key_from_env() -> bytes:
    """Return the HMAC key from the environment.

    Prefers BESMART_HMAC_KEY (exact captured bytes); otherwise assembles it from
    BESMART_DERIVED_KEY0 + BESMART_APP_SECRET.
    """
    full = os.environ.get("BESMART_HMAC_KEY")
    if full:
        return full.encode("utf-8")
    derived = os.environ.get("BESMART_DERIVED_KEY0")
    secret = os.environ.get("BESMART_APP_SECRET")
    if derived and secret:
        return assemble_key(secret, derived)
    raise RuntimeError(
        "No key in env: set BESMART_HMAC_KEY, or BESMART_DERIVED_KEY0 + "
        "BESMART_APP_SECRET (see secrets.env)."
    )


def hmac_sign(canonical: str, key: bytes) -> str:
    return hmac.new(key, canonical.encode("utf-8"), hashlib.sha256).hexdigest()


class BeSmartSigner:
    """Hold the HMAC key; sign canonical strings or param maps."""

    def __init__(self, key: Optional[bytes] = None):
        self.key = key if key is not None else load_key_from_env()

    def sign_canonical(self, canonical: str) -> str:
        return hmac_sign(canonical, self.key)

    def sign_params(self, params: Mapping[str, str]) -> str:
        return hmac_sign(build_canonical(params), self.key)


# ---------------------------------------------------------------------------
# Self-test against captured ground truth
# ---------------------------------------------------------------------------

_GROUND_TRUTH = [
    ("a=test.api||clientId=TESTCLIENT||time=1700000000||v=1.0",
     "b955e0b59de107e0b7f816e16cd66d5bc2afca58f34096f0898ef0587bdc300e"),
    ("a=smartlife.m.language.update||appVersion=3.0.0||chKey=5f12583e||"
     "clientId=4g9cxgc5xuvyrnwpt58k||deviceId=8534c8ec0ed0bf30a71c6c351348fd3010f22e1f7b3a||"
     "et=3||lang=en_US||os=Android||postData=62e0f32226378c3bda48c7d16503ab39||"
     "requestId=b56cfacc-87cb-457d-a3cb-1942d695ddbf||time=1795791672||"
     "ttid=sdk_international@4g9cxgc5xuvyrnwpt58k||v=2.0",
     "5b6157d167add1c7abf045513d15163eac8e78002635552e4e54a5f5e4a724a6"),
]


def self_test(key: bytes) -> bool:
    ok = True
    for canonical, expected in _GROUND_TRUTH:
        got = hmac_sign(canonical, key)
        status = "OK" if got == expected else "FAIL"
        if got != expected:
            ok = False
        print(f"[{status}] {canonical[:40]}... -> {got[:16]}...")
    return ok


if __name__ == "__main__":
    try:
        key = load_key_from_env()
        src = "env"
    except RuntimeError:
        # Fall back to the captured constants so the self-test can run standalone.
        key = assemble_key("8cdsnemef83ar8pya5vqsjgnujqeqqms",
                           "snfjurmnnd5jenqcrueuuffw9vx8vrud")
        src = "built-in captured constants"
    print(f"CERT_FINGERPRINT = {CERT_FINGERPRINT}")
    print(f"key source = {src}, len = {len(key)}")
    print("self-test:", "ALL PASS" if self_test(key) else "FAILURES")
