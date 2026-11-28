#!/usr/bin/env python3
"""Probe: does a1.tuyaeu.com accept a signed request with a PLAINTEXT postData
(no et=3 encryption)? If yes, the pure-Python client needs only the (solved) signer.
Pre-login token.get only — no password, benign."""
import json, time, uuid, urllib.parse, urllib.request, sys
from besmart_tuya_sign import build_canonical, hmac_sign, load_key_from_env

APP_ID = "4g9cxgc5xuvyrnwpt58k"
BASE = "https://a1.tuyaeu.com/api.json"
KEY = load_key_from_env()
EMAIL = "besmart@grimaldiresidence.com"
DEVICE_ID = "8534c8ec0ed0bf30a71c6c351348fd3010f22e1f7b3a"  # from capture; could randomize

def call(api, version, postdata_obj, extra=None, et=None):
    params = {
        "a": api, "v": version, "clientId": APP_ID, "os": "Android",
        "lang": "en", "appVersion": "3.0.0", "deviceId": DEVICE_ID,
        "ttid": "sdk_international@" + APP_ID,
        "time": str(int(time.time())), "requestId": str(uuid.uuid4()),
    }
    if et is not None:
        params["et"] = et
    if extra:
        params.update(extra)
    body = json.dumps(postdata_obj, separators=(",", ":"))
    params["postData"] = body
    canonical = build_canonical(params)
    params["sign"] = hmac_sign(canonical, KEY)
    # params (minus postData) in the query string; postData in the POST body
    query = {k: v for k, v in params.items() if k != "postData"}
    url = BASE + "?" + urllib.parse.urlencode(query)
    data = urllib.parse.urlencode({"postData": body}).encode()
    req = urllib.request.Request(url, data=data, method="POST", headers={
        "User-Agent": "Tuya/3.0.0 (Android)",
        "Content-Type": "application/x-www-form-urlencoded",
    })
    try:
        with urllib.request.urlopen(req, timeout=20) as r:
            return r.status, r.read().decode("utf-8", "replace")
    except urllib.error.HTTPError as e:
        return e.code, e.read().decode("utf-8", "replace")
    except Exception as e:
        return None, "EXC " + repr(e)

if __name__ == "__main__":
    for label, kw in [
        ("plaintext, no et", dict(et=None)),
        ("plaintext, et=0", dict(et="0")),
        ("plaintext, et=1", dict(et="1")),
    ]:
        st, body = call("smartlife.m.user.username.token.get", "2.0",
                        {"countryCode": "39", "username": EMAIL, "usernameType": "2"}, **kw)
        print(f"\n=== {label} -> HTTP {st} ===")
        print(body[:600])
