#!/usr/bin/env python3
"""
Pin the exact KEY layout for the BeSMART AC EVO2 signer.

Given ONE ground-truth (canonical, sign) pair captured on a device with
hook_sign.js, plus the runtime app_secret and the appId-derived key0, this tries
every plausible KEY-assembly layout and reports the one(s) whose
HMAC-SHA256(key, canonical) reproduces the observed sign.

Usage:
    python3 validate.py \
        --secret   <appSecret> \
        --derived0 <hex from read_keys_from_content(appId, t_s.bmp)[0]> \
        --canonical 'a=...||clientId=...||time=...' \
        --sign     <64-hex observed sign>

Or point it at a samples JSON (list of {"canonical","sign"}) with --samples;
a layout must reproduce ALL samples to be reported.

Capturing the inputs (no account needed for the first sample):
    frida -U -f com.besmartac.besmart -l hook_sign.js
  -> [APPINFO] setAppkey=... / setAppSecret=... / mAppId=... mAppSecret=...
  -> [SIGN] canonical=... sign=...   (open the app to the login screen)
"""
from __future__ import annotations

import argparse
import itertools
import json
import sys

from besmart_tuya_sign import KeyLayout, assemble_key, hmac_sign


def all_layouts():
    orders = [
        ("package", "cert", "derived", "secret"),  # documented default
        ("package", "cert", "secret", "derived"),
        ("package", "derived", "cert", "secret"),
        ("cert", "derived", "secret"),
        ("package", "cert", "derived", "secret", "package"),
    ]
    seps = [b"_"]
    cert_as = ["hex", "raw"]
    derived_as = ["raw", "hex"]
    cert_case = ["lower", "upper"]
    for order, sep, ca, da, cc in itertools.product(
            orders, seps, cert_as, derived_as, cert_case):
        yield KeyLayout(order=order, sep=sep, cert_as=ca, derived_as=da,
                        cert_hex_case=cc)


def layout_repr(l: KeyLayout) -> str:
    return (f"order={'+'.join(l.order)} sep={l.sep!r} "
            f"cert_as={l.cert_as}/{l.cert_hex_case} derived_as={l.derived_as}")


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--secret", required=True)
    ap.add_argument("--derived0", required=True,
                    help="hex string: read_keys_from_content(appId, t_s.bmp)[0]")
    ap.add_argument("--canonical")
    ap.add_argument("--sign")
    ap.add_argument("--samples", help="JSON list of {canonical, sign}")
    a = ap.parse_args()

    if a.samples:
        samples = json.load(open(a.samples))
    elif a.canonical and a.sign:
        samples = [{"canonical": a.canonical, "sign": a.sign}]
    else:
        ap.error("provide either --samples, or both --canonical and --sign")

    survivors = []
    for layout in all_layouts():
        try:
            key = assemble_key(a.secret, a.derived0, layout)
        except ValueError:
            continue
        if all(hmac_sign(s["canonical"], key).lower() == s["sign"].strip().lower()
               for s in samples):
            survivors.append(layout)

    print(f"tested {len(samples)} sample(s)")
    if survivors:
        print("\n=== MATCHING layout(s) — pin one of these in BeSmartSigner ===")
        for l in survivors:
            print("  ", layout_repr(l))
    else:
        print("\nNO layout matched. Re-check app_secret / derived0 / canonical "
              "(the canonical must be EXACTLY what hook_sign.js printed), then "
              "widen all_layouts().")
        sys.exit(1)


if __name__ == "__main__":
    main()
