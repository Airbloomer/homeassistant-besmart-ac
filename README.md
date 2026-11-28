# BeSmart A/C Evo2 — Home Assistant + Python

Local control for the **BeSmart A/C Evo2** air conditioner, a Tuya-based Wi-Fi A/C sold
by Riello S.p.A. in Europe under the BeSmart brand (iOS app
[id1594664026](https://apps.apple.com/app/id1594664026), Android
`com.besmartac.besmart`).

This repo is two things in one:

- **`besmart_ac/` Python package** — a pure-Python client that implements the Tuya
  OEM mobile-app signature algorithm specific to this app build. Logs into the owner's
  account and extracts each A/C's `localKey` — the one piece of state needed for 100%
  local control over the LAN. No emulator, no Frida, no vendor cloud at runtime.
- **`custom_components/besmart_ac/` Home Assistant integration** — adds each A/C as a
  `climate` entity (mode, target temperature, fan speed, on/off), using the cloud only
  for first-time device enumeration; every subsequent read and write is a direct LAN
  call to the A/C.

See [`docs/PROTOCOL.md`](docs/PROTOCOL.md) for the signer, encrypted-channel and login
details — all verified bit-for-bit against the stock app's traffic.

## Why

The BeSmart A/C app is a Tuya OEM reskin, but the account namespace is scoped to this
specific app (credentials from the main Smart Life or Tuya apps don't work), and the
app ID is not registered with Tuya's public IoT Platform — so the standard "sign up to
tuya.com and link your account" HA integrations can't see these devices. This client
talks to the same mobile endpoint the app itself uses.

## Installing — Home Assistant (HACS)

1. In HACS → Integrations → three-dot menu → **Custom repositories**.
2. Add `https://github.com/Airbloomer/homeassistant-besmart-ac` with category
   **Integration**.
3. Install **BeSmart A/C Evo2**, restart Home Assistant.
4. Settings → Devices & Services → **Add Integration** → BeSmart A/C Evo2.
5. Enter the email + password of the account used in the BeSmart app, then pick an A/C.
   Repeat the flow for each additional unit.

The password is used once to fetch device `localKey`s, then discarded; nothing ongoing
reaches the cloud. The integration advertises itself as `local_polling` for that
reason.

## Installing — manual

Copy `custom_components/besmart_ac/` into your HA config's `custom_components/`
directory, install the Python requirements inside the HA environment
(`pip install cryptography tinytuya`), and restart HA.

## Installing — Python library only

```
pip install besmart-ac    # once published to PyPI
# or, from a clone:
pip install .
```

Example:

```python
from besmart_ac import BeSmartCloud, BeSmartLAN, BeSmartClimate

cloud = BeSmartCloud()
cloud.login("me@example.com", "my-password", country_code="39")
for d in cloud.devices():
    print(d.name, d.dev_id, d.wan_ip, d.online)

# Then, on the LAN:
lan = BeSmartLAN(dev_id=d.dev_id, local_key=d.local_key, address="192.168.1.20")
state = BeSmartClimate.from_dps(lan.status())
print(state.power, state.mode, state.target_temp)
lan.set_dps(BeSmartClimate.cmd_power(True) | BeSmartClimate.cmd_target_temp(22, "c"))
```

## Limitations and caveats

- **EU only** right now. Only `a1.tuyaeu.com` is used; devices registered in other
  regions won't be reachable until the datacenter list is extended (one-line change).
- **Static HMAC key.** The signer uses constants extracted from the stock app build
  (v3.0.0). If Riello / the OEM rotates the app's signing credentials, the signer
  stops working for everyone until the keys are re-extracted.
- **No MFA / SMS login flows yet** — only email + password.
- **WAN IPs are not useful for LAN control.** The cloud returns the A/C's WAN IP (the
  router's public address); the integration scans the local network on setup to find
  each device's actual LAN IP, and rescans if it moves.

## Credits

Developed by reverse-engineering the stock Android app
(`com.besmartac.besmart` v3.0.0), using
[`jadx`](https://github.com/skylot/jadx) for Java decompilation and
[Frida](https://frida.re/) for runtime capture of the native HMAC call. Local protocol
code builds on [`tinytuya`](https://github.com/jasonacox/tinytuya).

Not affiliated with Riello S.p.A. or Tuya Inc.

## License

MIT. See [`LICENSE`](LICENSE).
