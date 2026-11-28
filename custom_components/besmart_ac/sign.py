"""BeSmart A/C Evo2 — Tuya mobile request signer.

    sign = lowercase_hex( HMAC_SHA256( KEY, canonical ) )

KEY is a 4-segment underscore-joined string whose exact layout is verified
against ground truth captured from the running app. See docs/PROTOCOL.md.
"""
from __future__ import annotations

import hashlib
import hmac
from typing import Mapping, Optional

from .const import APP_SECRET, CERT_HASH_HEX, DERIVED_KEY0, PACKAGE

# Fingerprint as the native lib formats it: UPPER-case, colon-separated.
CERT_FINGERPRINT = ":".join(
    CERT_HASH_HEX[i:i + 2].upper() for i in range(0, len(CERT_HASH_HEX), 2)
)

# Canonical-string separators.
_SEP = "||"
_KV = "="

# Whitelist of parameter keys included in the canonical string.
CANONICAL_KEYS = frozenset({
    "a", "v", "lat", "lon", "lang", "deviceId", "appVersion", "ttid",
    "isH5", "h5Token", "os", "clientId", "postData", "time", "requestId",
    "et", "n4h5", "sid", "chKey", "sp",
})


def swap(s: str) -> str:
    """ThingApiSignManager.swapSignString: s[8:16] + s[0:8] + s[24:32] + s[16:24]."""
    return s[8:16] + s[0:8] + s[24:32] + s[16:24]


def postdata_hash(body: str) -> str:
    """Hash the wire body for inclusion in the canonical string."""
    if not body:
        return ""
    return swap(hashlib.md5(body.encode("utf-8")).hexdigest())


def build_canonical(params: Mapping[str, str]) -> str:
    """Build the canonical string: whitelisted + non-empty keys, sorted, joined `k=v||…`."""
    parts = []
    for key in sorted(params.keys()):
        if key not in CANONICAL_KEYS:
            continue
        value = params[key]
        if value is None or value == "":
            continue
        if key == "postData":
            value = postdata_hash(value)
            if not value:
                continue
        parts.append(f"{key}{_KV}{value}")
    return _SEP.join(parts)


def assemble_key(app_secret: str = APP_SECRET,
                 derived_key0: str = DERIVED_KEY0,
                 cert_fingerprint: str = CERT_FINGERPRINT,
                 package: str = PACKAGE) -> bytes:
    """Assemble the HMAC key bytes (verified layout)."""
    return "_".join([package, cert_fingerprint, derived_key0, app_secret]).encode("utf-8")


def hmac_sign(canonical: str, key: bytes) -> str:
    return hmac.new(key, canonical.encode("utf-8"), hashlib.sha256).hexdigest()


class BeSmartSigner:
    """Hold the HMAC key; sign canonical strings or param maps."""

    def __init__(self, key: Optional[bytes] = None):
        self.key = key if key is not None else assemble_key()

    def sign_canonical(self, canonical: str) -> str:
        return hmac_sign(canonical, self.key)

    def sign_params(self, params: Mapping[str, str]) -> str:
        return hmac_sign(build_canonical(params), self.key)


# ---------------------------------------------------------------------------
# Self-test against captured ground truth.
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


def self_test(key: Optional[bytes] = None) -> bool:
    key = key if key is not None else assemble_key()
    ok = True
    for canonical, expected in _GROUND_TRUTH:
        got = hmac_sign(canonical, key)
        if got != expected:
            ok = False
    return ok
