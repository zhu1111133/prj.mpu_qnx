"""ECUPKI client access class.

This class loads and provides access to the ECUPKI client in ESCRYPTs
ClientLibray SDK
"""
from __future__ import annotations
import atexit
import logging
import ctypes
from ctypes.util import find_library
from typing import Generic, TypeVar
from kms_lib.kms.kms_exceptions import KmsError, KmsLoginError

__copyright__ = """
@copyright (c) 2023 by Robert Bosch GmbH. All rights reserved.

The reproduction, distribution and utilization of this file as
well as the communication of its contents to others without express
authorization is prohibited. Offenders will be held liable for the
payment of damages and can be prosecuted. All rights reserved
particularly in the event of the grant of a patent, utility model
or design.
"""

_T = TypeVar("_T")


class _SingletonMeta(type, Generic[_T]):
    """Metaclass for setting up EcupkiClient library as Singleton."""

    _instances: dict[_SingletonMeta[_T], _T] = {}

    def __call__(cls) -> _T:
        if cls not in cls._instances:
            cls._instances[cls] = super(_SingletonMeta, cls).__call__()
        return cls._instances[cls]


class EcupkiClient(metaclass=_SingletonMeta):
    """ECUPKI Proxy singelton class.

    This class is a Singleton so the (ESCRYPT) KMS EcupkiClient library will only
    be loaded once even if instantiated multiple time from multiple places (per
    process). Smart card PIN must be set via setPIN() before start using
    Ecupkiclient.
    """

    LIB_NAME = "ecupkiclient"

    STATUS_OK = 0

    def __init__(self) -> None:
        """Constructor method."""
        self._logger = logging.getLogger()
        self._logger.info(f"Loading {self.LIB_NAME} library")
        self._pin_stored = False
        url = find_library(EcupkiClient.LIB_NAME)

        # Throw exception with more specific information when ESCRYPTs ClientLibrary is not
        # installed, or the wrong version is installed.
        if url is None:
            raise KmsError("ESCRYPTs ClientLibrary SDK is not installed!") from None
        try:
            self._client_lib = ctypes.cdll.LoadLibrary(url)
        except OSError as ex:
            msg = (
                "Could not load ESCRYPTs EcupkiClient, please check that the correct "
                f"version is installed. - Error: {str(ex)}"
            )
            self._logger.error(msg)
            raise KmsError(msg) from None

        err = self._client_lib.escrypt_ecupki_client_init()
        if not self.is_successful_statuscode(err):
            self._logger.error("KMS ECUPKI Proxy initialization failed")
            raise KmsError(self.get_error_message(err))

        sdk_version = self._client_lib.escrypt_ecupki_client_getSdkVersion()
        lib_version = self._client_lib.escrypt_ecupki_client_getInterfaceVersion()

        self._logger.debug("---------------------------------")
        self._logger.debug("Loaded EcupkiClient Library")
        self._logger.debug(
            f"Client Library SDK version: "
            f"{self._major(sdk_version)}."
            f"{self._minor(sdk_version)}."
            f"{self._patch(sdk_version)}"
        )
        self._logger.debug(
            f"Library Interface version: "
            f"{self._major(lib_version)}."
            f"{self._minor(lib_version)}."
            f"{self._patch(lib_version)}"
        )
        self._logger.debug("---------------------------------")

        # Make sure KMS connection will be cleaned up when terminated
        atexit.register(self._cleanup)

    def _major(self, version: int) -> int:
        """Get the major part from a version.

        :param version: The version number (returned from KMS)
        :returns: The 'Major' part of the version number
        """
        return (version >> 24) & 0xFF

    def _minor(self, version: int) -> int:
        """Get the minor part from a version.

        :param version: The version number (returned from KMS)
        :returns: The 'Minor' part of the version number
        """
        return (version >> 16) & 0xFF

    def _patch(self, version: int) -> int:
        """Gets the patch part from a version.

        :param version: The version number (returned from KMS)
        :returns: The 'Patch' part of the version number
        """
        return (version >> 8) & 0xFF

    def _cleanup(self) -> None:
        """Cleans up KMS session.

        Cleanup function which clears the Smartcard PIN in KMS and frees up
        resources allocated for the KMS session
        """
        self.clear_pin()
        self._logger.info("Deinitializing KMS ECUPKI")
        self._client_lib.escrypt_ecupki_client_cleanup()

    def get_error_message(self, error_code: int) -> str:
        """Get the error message from an KMS error code.

        :param error_code: The KMS error code
        :returns: The error message
        """
        self._client_lib.escrypt_ecupki_client_getLastErrorMsg.restype = ctypes.c_char_p
        message: bytes = self._client_lib.escrypt_ecupki_client_getLastErrorMsg()
        return message.decode("utf-8")

    def is_successful_statuscode(self, status_code: int) -> bool:
        """Checks if KMS status code is successful.

        Helper function to check return codes returned by the ESCRYPT
        EcupkiClient library. This function allows for more detailed error
        messages to be logged in case of error code returned from the ecupki
        library.

        :param status_code: Status code
        :returns: If the error code is successful or not
        """
        # First check success to return early
        if status_code == self.STATUS_OK:
            return True

        err_str = self.get_error_message(status_code)
        self._logger.error(f"KMS ECUPKI Error {status_code}: [{err_str}]")
        return False

    def get_handle(self) -> ctypes.CDLL:
        """Get a handle to the loaded EcupkiClient.

        :returns: A handle to the loaded EcupkiClient
        """
        return self._client_lib

    def set_pin(self, pin: str) -> None:
        """Sets the PIN in KMS.

        Calling this multiple time will reset the PIN.

        .. note::
            This must be set before start using the API

        :param pin: The ESCRYPT smart card PIN
        :raises KMSExceptions: If an error occur while setting smart card PIN in KMS see
                :mod:`~kms_lib.util.KMSExceptions` for more info
        """
        self._logger.debug("Setting smart card PIN for the EcupkiClient library")
        err: int = self._client_lib.escrypt_ecupki_client_setTokenPasswd(
            ctypes.c_char_p(pin.encode("utf-8"))
        )
        if not self.is_successful_statuscode(err):
            self._pin_stored = False
            raise KmsLoginError(self.get_error_message(err))
        self._pin_stored = True

    def clear_pin(self) -> None:
        """Clears the PIN in KMS (if set)"""
        if self._pin_stored:
            self._logger.debug("Clearing Smartcard PIN in KMS EcupkiClient")
            self._client_lib.escrypt_ecupki_client_clearTokenPasswd()
            self._pin_stored = False

    def is_pin_set(self) -> bool:
        """Checks if PIN has been stored in KMS.

        :returns: True if PIN has been set in KMS, otherwise False
        """
        self._logger.info(f"PIN set: {self._pin_stored}")
        return self._pin_stored
