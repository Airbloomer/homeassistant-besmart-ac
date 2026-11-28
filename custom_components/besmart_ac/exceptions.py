"""Exception hierarchy for besmart_ac."""
from __future__ import annotations


class BeSmartError(Exception):
    """Base class for all besmart_ac errors."""


class AuthError(BeSmartError):
    """Login failed (wrong email, wrong password, MFA, etc.)."""


class NetworkError(BeSmartError):
    """Transport-level failure or non-2xx HTTP response."""


class APIError(BeSmartError):
    """Tuya server returned a non-success body."""

    def __init__(self, code: str, message: str):
        super().__init__(f"{code}: {message}")
        self.code = code
        self.message = message
