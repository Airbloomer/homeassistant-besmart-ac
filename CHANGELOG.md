# Changelog

## 0.1.0 — 2026-11-28

Initial release.

- Pure-Python client for the BeSmart A/C Evo2 app's Tuya OEM mobile API: signer,
  AES-GCM encrypted channel, email + password login, device enumeration (returns
  per-device `localKey`).
- Home Assistant integration (`custom_components/besmart_ac/`) exposing each A/C as
  a `climate` entity. Cloud used only for one-time discovery; all control is LAN.
- HACS-compatible (`hacs.json`).
- Tested on Riello BeSmart A/C Evo2 units, firmware pv 2.2, Android app v3.0.0.
