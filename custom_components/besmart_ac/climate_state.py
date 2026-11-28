"""High-level climate model mapping Tuya dps to familiar HVAC concepts."""
from __future__ import annotations

import dataclasses
import enum
from typing import Any, Dict, Optional

from .const import (
    ALL_FAN_SPEEDS, ALL_MODES, DP_CURRENT_TEMP, DP_ECO, DP_FAN, DP_MAX_TEMP,
    DP_MIN_TEMP, DP_MODE, DP_POWER, DP_SETPOINT, DP_SWING_H, DP_SWING_V, DP_UNIT,
    FAN_AUTO, FAN_HIGH, FAN_LOW, FAN_MID, MODE_AUTO, MODE_COOL, MODE_DRY, MODE_FAN,
    MODE_HEAT,
)


class Mode(str, enum.Enum):
    HEAT = MODE_HEAT
    COOL = MODE_COOL
    DRY = MODE_DRY
    FAN = MODE_FAN
    AUTO = MODE_AUTO


class FanSpeed(str, enum.Enum):
    AUTO = FAN_AUTO
    LOW = FAN_LOW
    MID = FAN_MID
    HIGH = FAN_HIGH


@dataclasses.dataclass
class BeSmartClimate:
    """A snapshot of one AC's state, parsed from its dps map."""
    power: bool
    mode: Optional[Mode]
    fan: Optional[FanSpeed]
    target_temp: float
    current_temp: Optional[float]
    unit: str              # 'c' or 'f'
    min_temp: float
    max_temp: float
    eco: bool
    swing_v: str
    swing_h: str

    @classmethod
    def from_dps(cls, dps: Dict[str, Any]) -> "BeSmartClimate":
        def _flt(k, default=None):
            v = dps.get(k)
            try:
                return float(v) if v is not None else default
            except (TypeError, ValueError):
                return default

        unit = str(dps.get(DP_UNIT) or "c").lower()
        # In Celsius mode the device uses whole degrees; in Fahrenheit, half-degrees.
        scale = 1.0 if unit == "c" else 0.5

        raw_mode = dps.get(DP_MODE)
        mode = Mode(raw_mode) if raw_mode in ALL_MODES else None
        raw_fan = dps.get(DP_FAN)
        fan = FanSpeed(raw_fan) if raw_fan in ALL_FAN_SPEEDS else None

        return cls(
            power=bool(dps.get(DP_POWER)),
            mode=mode,
            fan=fan,
            target_temp=(_flt(DP_SETPOINT) or 0) * scale,
            current_temp=(_flt(DP_CURRENT_TEMP) * scale) if DP_CURRENT_TEMP in dps else None,
            unit=unit,
            min_temp=(_flt(DP_MIN_TEMP) or 16) * scale,
            max_temp=(_flt(DP_MAX_TEMP) or 32) * scale,
            eco=bool(dps.get(DP_ECO)),
            swing_v=str(dps.get(DP_SWING_V) or ""),
            swing_h=str(dps.get(DP_SWING_H) or ""),
        )

    # ----- outbound command builders --------------------------------------

    @staticmethod
    def cmd_power(on: bool) -> Dict[str, Any]:
        return {DP_POWER: bool(on)}

    @staticmethod
    def cmd_mode(mode: Mode) -> Dict[str, Any]:
        return {DP_MODE: mode.value}

    @staticmethod
    def cmd_fan(fan: FanSpeed) -> Dict[str, Any]:
        return {DP_FAN: fan.value}

    @staticmethod
    def cmd_target_temp(temp_c: float, unit: str = "c") -> Dict[str, Any]:
        scale = 1.0 if unit == "c" else 2.0
        return {DP_SETPOINT: int(round(temp_c * scale))}
