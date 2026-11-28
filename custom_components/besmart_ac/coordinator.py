"""Poll one BeSmart AC over the LAN on a timer; fall back to re-scan if the IP moved."""
from __future__ import annotations

import logging
from datetime import timedelta
from typing import Any, Dict, Optional

from homeassistant.config_entries import ConfigEntry
from homeassistant.core import HomeAssistant
from homeassistant.helpers.update_coordinator import DataUpdateCoordinator, UpdateFailed

from .climate_state import BeSmartClimate
from .const import (
    CONF_ADDRESS, CONF_DEV_ID, CONF_LOCAL_KEY, CONF_NAME, DEFAULT_SCAN_INTERVAL, DOMAIN,
)
from .lan import BeSmartLAN, find_ip

_LOGGER = logging.getLogger(__name__)


class BeSmartCoordinator(DataUpdateCoordinator[BeSmartClimate]):
    """One coordinator per AC. Owns the LAN socket and the parsed climate state."""

    def __init__(self, hass: HomeAssistant, entry: ConfigEntry):
        super().__init__(
            hass, _LOGGER,
            name=f"{DOMAIN}:{entry.data.get(CONF_NAME, entry.entry_id)}",
            update_interval=timedelta(seconds=DEFAULT_SCAN_INTERVAL),
        )
        self.entry = entry
        self.dev_id: str = entry.data[CONF_DEV_ID]
        self.local_key: str = entry.data[CONF_LOCAL_KEY]
        self.address: str = entry.data[CONF_ADDRESS]
        self._lan: Optional[BeSmartLAN] = None

    def _connect(self) -> BeSmartLAN:
        if self._lan is None:
            self._lan = BeSmartLAN(self.dev_id, self.local_key, self.address)
        return self._lan

    async def _async_update_data(self) -> BeSmartClimate:
        try:
            dps = await self.hass.async_add_executor_job(self._poll_dps)
        except Exception as exc:
            # Try one LAN rescan in case the router moved the IP.
            await self._reconnect_after_scan()
            try:
                dps = await self.hass.async_add_executor_job(self._poll_dps)
            except Exception as exc2:
                raise UpdateFailed(f"LAN poll failed for {self.dev_id}: {exc2}") from exc2
        return BeSmartClimate.from_dps(dps)

    def _poll_dps(self) -> Dict[str, Any]:
        lan = self._connect()
        return lan.status()

    async def _reconnect_after_scan(self) -> None:
        new_ip = await self.hass.async_add_executor_job(find_ip, self.dev_id, 8)
        if new_ip and new_ip != self.address:
            _LOGGER.info("BeSmart %s moved: %s -> %s", self.dev_id, self.address, new_ip)
            self.address = new_ip
            self.hass.config_entries.async_update_entry(
                self.entry, data={**self.entry.data, CONF_ADDRESS: new_ip},
            )
        if self._lan is not None:
            await self.hass.async_add_executor_job(self._lan.close)
            self._lan = None

    async def async_send(self, updates: Dict[str, Any]) -> None:
        """Push one or more dp updates and refresh."""
        def _do():
            return self._connect().set_dps(updates)
        try:
            await self.hass.async_add_executor_job(_do)
        except Exception as exc:
            _LOGGER.warning("set_dps failed on %s: %s", self.dev_id, exc)
            await self._reconnect_after_scan()
            await self.hass.async_add_executor_job(_do)
        await self.async_request_refresh()

    async def async_shutdown(self) -> None:
        if self._lan is not None:
            await self.hass.async_add_executor_job(self._lan.close)
            self._lan = None
