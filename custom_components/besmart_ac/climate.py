"""BeSmart AC climate entity."""
from __future__ import annotations

from typing import Any, Optional

from homeassistant.components.climate import (
    ClimateEntity, ClimateEntityFeature, HVACMode,
)
from homeassistant.components.climate.const import (
    FAN_AUTO, FAN_HIGH, FAN_LOW, FAN_MEDIUM,
)
from homeassistant.config_entries import ConfigEntry
from homeassistant.const import ATTR_TEMPERATURE, PRECISION_WHOLE, UnitOfTemperature
from homeassistant.core import HomeAssistant
from homeassistant.helpers.entity_platform import AddEntitiesCallback
from homeassistant.helpers.update_coordinator import CoordinatorEntity

from .climate_state import BeSmartClimate, FanSpeed, Mode
from .const import CONF_DEV_ID, CONF_NAME, DOMAIN
from .coordinator import BeSmartCoordinator


_MODE_TO_HVAC = {
    Mode.HEAT: HVACMode.HEAT,
    Mode.COOL: HVACMode.COOL,
    Mode.DRY: HVACMode.DRY,
    Mode.FAN: HVACMode.FAN_ONLY,
    Mode.AUTO: HVACMode.AUTO,
}
_HVAC_TO_MODE = {v: k for k, v in _MODE_TO_HVAC.items()}

_FAN_TO_HA = {
    FanSpeed.AUTO: FAN_AUTO,
    FanSpeed.LOW: FAN_LOW,
    FanSpeed.MID: FAN_MEDIUM,
    FanSpeed.HIGH: FAN_HIGH,
}
_HA_TO_FAN = {v: k for k, v in _FAN_TO_HA.items()}


async def async_setup_entry(
    hass: HomeAssistant, entry: ConfigEntry, async_add_entities: AddEntitiesCallback,
) -> None:
    coordinator: BeSmartCoordinator = hass.data[DOMAIN][entry.entry_id]
    async_add_entities([BeSmartClimateEntity(coordinator, entry)])


class BeSmartClimateEntity(CoordinatorEntity[BeSmartCoordinator], ClimateEntity):
    """One BeSmart AC exposed as a climate entity."""

    _attr_has_entity_name = True
    _attr_name = None
    _attr_temperature_unit = UnitOfTemperature.CELSIUS
    _attr_precision = PRECISION_WHOLE
    _attr_target_temperature_step = 1.0
    _attr_hvac_modes = [
        HVACMode.OFF, HVACMode.HEAT, HVACMode.COOL, HVACMode.DRY,
        HVACMode.FAN_ONLY, HVACMode.AUTO,
    ]
    _attr_fan_modes = [FAN_AUTO, FAN_LOW, FAN_MEDIUM, FAN_HIGH]
    _attr_supported_features = (
        ClimateEntityFeature.TARGET_TEMPERATURE
        | ClimateEntityFeature.FAN_MODE
        | ClimateEntityFeature.TURN_ON
        | ClimateEntityFeature.TURN_OFF
    )

    def __init__(self, coordinator: BeSmartCoordinator, entry: ConfigEntry):
        super().__init__(coordinator)
        self._entry = entry
        self._attr_unique_id = entry.data[CONF_DEV_ID]
        self._attr_device_info = {
            "identifiers": {(DOMAIN, entry.data[CONF_DEV_ID])},
            "name": entry.data.get(CONF_NAME, "BeSmart A/C"),
            "manufacturer": "Riello S.p.A.",
            "model": "BeSmart A/C Evo2",
        }

    # ----- state accessors -------------------------------------------------

    @property
    def _state(self) -> Optional[BeSmartClimate]:
        return self.coordinator.data

    @property
    def hvac_mode(self) -> HVACMode:
        s = self._state
        if s is None or not s.power:
            return HVACMode.OFF
        return _MODE_TO_HVAC.get(s.mode, HVACMode.AUTO)

    @property
    def current_temperature(self) -> Optional[float]:
        return self._state.current_temp if self._state else None

    @property
    def target_temperature(self) -> Optional[float]:
        return self._state.target_temp if self._state else None

    @property
    def min_temp(self) -> float:
        return self._state.min_temp if self._state else 16.0

    @property
    def max_temp(self) -> float:
        return self._state.max_temp if self._state else 32.0

    @property
    def fan_mode(self) -> Optional[str]:
        if self._state is None or self._state.fan is None:
            return None
        return _FAN_TO_HA.get(self._state.fan)

    # ----- commands --------------------------------------------------------

    async def async_turn_on(self) -> None:
        await self.coordinator.async_send(BeSmartClimate.cmd_power(True))

    async def async_turn_off(self) -> None:
        await self.coordinator.async_send(BeSmartClimate.cmd_power(False))

    async def async_set_hvac_mode(self, hvac_mode: HVACMode) -> None:
        if hvac_mode == HVACMode.OFF:
            await self.coordinator.async_send(BeSmartClimate.cmd_power(False))
            return
        mode = _HVAC_TO_MODE.get(hvac_mode)
        updates = BeSmartClimate.cmd_power(True)
        if mode is not None:
            updates.update(BeSmartClimate.cmd_mode(mode))
        await self.coordinator.async_send(updates)

    async def async_set_temperature(self, **kwargs: Any) -> None:
        temp = kwargs.get(ATTR_TEMPERATURE)
        if temp is None:
            return
        unit = self._state.unit if self._state else "c"
        await self.coordinator.async_send(BeSmartClimate.cmd_target_temp(float(temp), unit))

    async def async_set_fan_mode(self, fan_mode: str) -> None:
        fan = _HA_TO_FAN.get(fan_mode)
        if fan is None:
            return
        await self.coordinator.async_send(BeSmartClimate.cmd_fan(fan))
