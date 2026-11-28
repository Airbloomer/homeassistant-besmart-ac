"""Config flow: cloud login once, then one entry per selected AC."""
from __future__ import annotations

import logging
from typing import Any, Dict, List, Optional

import voluptuous as vol
from homeassistant.config_entries import ConfigFlow
from homeassistant.data_entry_flow import FlowResult

from .cloud import BeSmartCloud, Device
from .const import (
    CONF_ADDRESS, CONF_COUNTRY, CONF_DEV_ID, CONF_EMAIL, CONF_LOCAL_KEY, CONF_NAME,
    CONF_PASSWORD, DOMAIN,
)
from .exceptions import AuthError, BeSmartError
from .lan import find_ip

_LOGGER = logging.getLogger(__name__)


class BeSmartConfigFlow(ConfigFlow, domain=DOMAIN):
    """One cloud login unlocks one config entry per discovered AC."""

    VERSION = 1

    def __init__(self) -> None:
        self._devices: List[Device] = []

    async def async_step_user(self, user_input: Optional[Dict[str, Any]] = None) -> FlowResult:
        errors: Dict[str, str] = {}
        if user_input is not None:
            email = user_input[CONF_EMAIL].strip()
            password = user_input[CONF_PASSWORD]
            country = user_input.get(CONF_COUNTRY, "39")
            try:
                self._devices = await self.hass.async_add_executor_job(
                    _login_and_list, email, password, country,
                )
            except AuthError:
                errors["base"] = "invalid_auth"
            except BeSmartError as e:
                _LOGGER.warning("BeSmart cloud call failed: %s", e)
                errors["base"] = "cannot_connect"
            else:
                if not self._devices:
                    return self.async_abort(reason="no_devices_found")
                return await self.async_step_pick_device()

        return self.async_show_form(
            step_id="user",
            data_schema=vol.Schema({
                vol.Required(CONF_EMAIL): str,
                vol.Required(CONF_PASSWORD): str,
                vol.Required(CONF_COUNTRY, default="39"): str,
            }),
            errors=errors,
        )

    async def async_step_pick_device(
        self, user_input: Optional[Dict[str, Any]] = None,
    ) -> FlowResult:
        if user_input is not None:
            dev_id = user_input[CONF_DEV_ID]
            device = next(d for d in self._devices if d.dev_id == dev_id)
            await self.async_set_unique_id(dev_id)
            self._abort_if_unique_id_configured()
            # Try LAN rediscovery; fall back to wan_ip (which won't work for control
            # but keeps the entry creatable so the user can fix it after).
            ip = await self.hass.async_add_executor_job(find_ip, dev_id, 10)
            return self.async_create_entry(
                title=device.name,
                data={
                    CONF_DEV_ID: device.dev_id,
                    CONF_LOCAL_KEY: device.local_key,
                    CONF_ADDRESS: ip or device.wan_ip,
                    CONF_NAME: device.name,
                },
            )

        choices = {d.dev_id: f"{d.name} ({d.dev_id[-6:]})" for d in self._devices}
        return self.async_show_form(
            step_id="pick_device",
            data_schema=vol.Schema({vol.Required(CONF_DEV_ID): vol.In(choices)}),
        )


def _login_and_list(email: str, password: str, country: str) -> List[Device]:
    cloud = BeSmartCloud()
    cloud.login(email, password, country_code=country)
    return cloud.devices()
