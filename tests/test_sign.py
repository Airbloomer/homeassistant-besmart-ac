"""Unit tests for the signer. These are pure-Python and need no network."""
from __future__ import annotations

import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent.parent / "custom_components"))

from besmart_ac.sign import (  # noqa: E402
    CERT_FINGERPRINT, assemble_key, build_canonical, hmac_sign, postdata_hash,
    self_test, swap,
)


def test_swap_is_32_char_permutation():
    s = "0123456789abcdef0123456789abcdef"
    out = swap(s)
    assert out == s[8:16] + s[0:8] + s[24:32] + s[16:24]
    assert len(out) == 32


def test_cert_fingerprint_is_upper_colon_hex():
    assert CERT_FINGERPRINT.startswith("8D:2B:E5:D2:")
    assert CERT_FINGERPRINT.endswith(":D6:DC:6C")
    assert all(c in "0123456789ABCDEF:" for c in CERT_FINGERPRINT)


def test_canonical_drops_empty_and_unlisted():
    canonical = build_canonical({
        "a": "api", "v": "1.0", "clientId": "cid", "time": "", "foo": "bar",
    })
    assert canonical == "a=api||clientId=cid||v=1.0"


def test_postdata_hash_empty_is_empty():
    assert postdata_hash("") == ""


def test_signer_matches_ground_truth():
    assert self_test() is True


def test_assemble_key_shape():
    key = assemble_key()
    # Three underscore separators join the 4 segments
    # (package, cert fingerprint, derivedKey0, appSecret).
    assert key.count(b"_") == 3
    assert key.startswith(b"com.besmartac.besmart_8D:")
    assert key.endswith(b"_8cdsnemef83ar8pya5vqsjgnujqeqqms")


def test_hmac_sign_hex_length():
    sig = hmac_sign("a=x", assemble_key())
    assert len(sig) == 64
    int(sig, 16)  # raises if not hex
