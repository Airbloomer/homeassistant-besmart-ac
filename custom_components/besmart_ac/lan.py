"""LAN control for a BeSmart A/C over Tuya protocol 3.3 (pv 2.2).

Wraps `tinytuya` to give a stable surface. If tinytuya isn't installed, importing
this module raises ImportError at use-time; the cloud client works without it.
"""
from __future__ import annotations

from typing import Any, Dict, List, Optional

try:
    import tinytuya  # type: ignore
except ImportError:  # pragma: no cover
    tinytuya = None  # type: ignore


class BeSmartLAN:
    """One AC, controlled on the LAN.

    `address` is the LAN IP (e.g. "192.168.1.20"); the cloud-reported `wan_ip`
    does NOT work for LAN control. Use `scan()` to discover LAN IPs.
    """

    def __init__(self, dev_id: str, local_key: str, address: str,
                 version: float = 3.3, persistent: bool = True):
        if tinytuya is None:
            raise ImportError("tinytuya is required for LAN control; install `tinytuya`.")
        self.dev_id = dev_id
        self.address = address
        self._dev = tinytuya.OutletDevice(
            dev_id=dev_id, address=address, local_key=local_key, version=version,
        )
        if persistent:
            self._dev.set_socketPersistent(True)

    def status(self) -> Dict[str, Any]:
        """Return `{dp_key: value}` of the current state."""
        resp = self._dev.status()
        return dict(resp.get("dps") or {})

    def set_dp(self, dp: str, value: Any) -> Dict[str, Any]:
        """Set a single data point; return the device's new dps map."""
        resp = self._dev.set_value(dp, value)
        return dict((resp or {}).get("dps") or {})

    def set_dps(self, updates: Dict[str, Any]) -> Dict[str, Any]:
        """Set multiple data points in one request."""
        resp = self._dev.set_multiple_values(updates)
        return dict((resp or {}).get("dps") or {})

    def close(self) -> None:
        try:
            self._dev.close()
        except Exception:
            pass


def scan(duration: int = 10) -> List[Dict[str, Any]]:
    """Broadcast-scan the local network for Tuya devices.

    Returns a list of `{'devId', 'ip', 'version'}` for each device seen.
    """
    if tinytuya is None:
        raise ImportError("tinytuya is required for LAN scan; install `tinytuya`.")
    found: List[Dict[str, Any]] = []
    devices: Dict[str, Dict[str, Any]] = tinytuya.deviceScan(
        verbose=False, scantime=duration, color=False, forcescan=False,
    )
    for _ip, info in (devices or {}).items():
        if not info.get("gwId"):
            continue
        found.append({
            "devId": info["gwId"],
            "ip": info.get("ip", ""),
            "version": info.get("version", ""),
        })
    return found


def find_ip(dev_id: str, duration: int = 10) -> Optional[str]:
    """Scan the LAN and return the IP of `dev_id`, or None if not seen."""
    for d in scan(duration):
        if d["devId"] == dev_id:
            return d["ip"] or None
    return None
