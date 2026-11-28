"""BeSmart A/C Evo2 — Python library + Home Assistant integration.

Library consumers (standalone, pip-installed):
    from besmart_ac import BeSmartCloud, BeSmartLAN, BeSmartClimate

HA entry points (async_setup_entry / async_unload_entry) live here too, but their
HA imports are lazy — they only fire when HA calls them, so the library imports
cleanly in an environment without Home Assistant installed.
"""
from __future__ import annotations

from .climate_state import BeSmartClimate, FanSpeed, Mode
from .cloud import BeSmartCloud, Device, Session
from .exceptions import APIError, AuthError, BeSmartError, NetworkError
from .lan import BeSmartLAN
from .sign import BeSmartSigner

__all__ = [
    "APIError",
    "AuthError",
    "BeSmartClimate",
    "BeSmartCloud",
    "BeSmartError",
    "BeSmartLAN",
    "BeSmartSigner",
    "Device",
    "FanSpeed",
    "Mode",
    "NetworkError",
    "Session",
]

__version__ = "0.1.0"


async def async_setup_entry(hass, entry):
    """HA entry point. Imports pulled in lazily so the library is HA-free."""
    from .const import DOMAIN, PLATFORMS
    from .coordinator import BeSmartCoordinator

    hass.data.setdefault(DOMAIN, {})
    coordinator = BeSmartCoordinator(hass, entry)
    await coordinator.async_config_entry_first_refresh()
    hass.data[DOMAIN][entry.entry_id] = coordinator
    await hass.config_entries.async_forward_entry_setups(entry, PLATFORMS)
    return True


async def async_unload_entry(hass, entry):
    """HA unload entry. Also lazy-imports HA bits."""
    from .const import DOMAIN, PLATFORMS

    unloaded = await hass.config_entries.async_unload_platforms(entry, PLATFORMS)
    if unloaded:
        coordinator = hass.data[DOMAIN].pop(entry.entry_id)
        await coordinator.async_shutdown()
    return unloaded
