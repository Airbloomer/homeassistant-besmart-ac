"""Constants for the besmart_ac library and the Home Assistant integration.

Two groups:

- **Library constants** (APP_ID, DP_*, MODE_*, FAN_*): static, extracted from the
  BeSmart A/C Evo2 Android app build, verified against the live server.
- **HA constants** (DOMAIN, CONF_*, PLATFORMS): only meaningful inside Home
  Assistant; harmless to export to library consumers.
"""
from __future__ import annotations

# ---------------------------------------------------------------------------
# Library — app build constants
# ---------------------------------------------------------------------------

PACKAGE = "com.besmartac.besmart"
APP_VERSION = "3.0.0"

# Client credentials (from BuildConfig.smali of the stock APK).
APP_ID = "4g9cxgc5xuvyrnwpt58k"
APP_SECRET = "8cdsnemef83ar8pya5vqsjgnujqeqqms"
TTID_TEMPLATE = "sdk_international@" + APP_ID

# Signing-cert SHA-256 of the stock APK.
CERT_HASH_HEX = "8d2be5d28040a323e0b05e7d7db57d2611bc58cbb5518b4d191057caa9d6dc6c"

# Fourth HMAC-key segment: 32-char ASCII "derivedKey0" from the native lib.
# Dumped from the Frida hook on the running app's HMAC call; used RAW (not hex).
DERIVED_KEY0 = "snfjurmnnd5jenqcrueuuffw9vx8vrud"

# chKey is a required request parameter; its value is a per-app constant observed
# on every captured request. Not actually a key — the server treats it as a tag.
CH_KEY = "5f12583e"

# Default EU data center for this OEM; use country code "39" (Italy).
DEFAULT_DC = "a1.tuyaeu.com"
DEFAULT_COUNTRY = "39"
DEFAULT_LANG = "en_US"

# ---- Tuya AC data points for this specific device family (pv 2.2) ----
DP_POWER = "1"           # bool  — on/off
DP_SETPOINT = "2"        # int   — target temperature °C
DP_CURRENT_TEMP = "3"    # int   — current ambient (half-degrees when dp 19 != 'c')
DP_MODE = "4"            # enum  — 'hot' | 'cold' | 'wet' | 'wind' | 'auto'
DP_FAN = "5"             # enum  — 'auto' | 'low' | 'mid' | 'high'
DP_ECO = "8"             # bool  — eco / quiet
DP_UNIT = "19"           # enum  — 'c' | 'f'
DP_MIN_TEMP = "23"       # int   — device-reported minimum setpoint
DP_MAX_TEMP = "24"       # int   — device-reported maximum setpoint
DP_SWING_V = "117"       # enum  — 'ud_00' .. (vertical swing position)
DP_SWING_H = "118"       # enum  — 'lr_00' .. (horizontal swing position)

MODE_HEAT = "hot"
MODE_COOL = "cold"
MODE_DRY = "wet"
MODE_FAN = "wind"
MODE_AUTO = "auto"
ALL_MODES = (MODE_HEAT, MODE_COOL, MODE_DRY, MODE_FAN, MODE_AUTO)

FAN_AUTO = "auto"
FAN_LOW = "low"
FAN_MID = "mid"
FAN_HIGH = "high"
ALL_FAN_SPEEDS = (FAN_AUTO, FAN_LOW, FAN_MID, FAN_HIGH)

# ---------------------------------------------------------------------------
# Home Assistant integration constants
# ---------------------------------------------------------------------------

DOMAIN = "besmart_ac"
PLATFORMS = ["climate"]

CONF_EMAIL = "email"
CONF_PASSWORD = "password"
CONF_COUNTRY = "country_code"
CONF_SESSION = "session"
CONF_DEVICES = "devices"

CONF_DEV_ID = "dev_id"
CONF_LOCAL_KEY = "local_key"
CONF_ADDRESS = "address"
CONF_NAME = "name"

DEFAULT_SCAN_INTERVAL = 15  # seconds between LAN polls
