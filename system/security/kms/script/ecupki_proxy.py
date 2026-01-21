"""KMS key derivation.

EcupkiProxy is a proxy for communication with the Escrypt KMS ECUPKI server.

The EcupkiProxy module handles communication to the KMS server and provides an
API towards the Key derive App using a KMS smart card.
The EcupkiProxy is used to get passwords (for encryption) derived from a key on
the KMS server using either the key id or a slot name (if created).
"""
from __future__ import annotations
import ctypes
from enum import Enum
import logging

from kms_lib.kms.kms_exceptions import KmsKeyDerivationError
# from lib_ecupki_client import EcupkiClient
from lib_ecupki_client import EcupkiClient
from kms_lib.kms.kms_proxy import KmsProxy

__copyright__ = """
@copyright (c) 2024 by Robert Bosch GmbH. All rights reserved.

The reproduction, distribution and utilization of this file as
well as the communication of its contents to others without express
authorization is prohibited. Offenders will be held liable for the
payment of damages and can be prosecuted. All rights reserved
particularly in the event of the grant of a patent, utility model
or design.
"""


class Mechanism(str, Enum):
    """Supported Key derivation mechanism."""

    ECUPKI_MECH_KDF_CM_HMAC_RIPEMD160_ = "KDF_CM_HMAC_RIPEMD160"
    ECUPKI_MECH_KDF_CM_HMAC_SHA256_ =  "KDF_CM_HMAC_SHA256"


class EcupkiProxy(KmsProxy):
    """ECUPKI proxy class.

    This class exposes the ECUPKI parts of the (ESCRYPT) KMS ClientLibrary SDK
    """

    def __init__(self) -> None:
        """Constructor method."""
        self._logger = logging.getLogger()
        self._logger.info("Initializing KMS ECUPKI Proxy")
        super().__init__(EcupkiClient())

    def derive_key_from_keyid(
        self,
        key_id: int,
        label: bytes,
        context: bytes,
        mechanism: Mechanism = Mechanism.ECUPKI_MECH_KDF_CM_HMAC_SHA256_ ,
        derivedkey_len: int = 32,
    ) -> bytes:
        """Get password using KMS key id and detailed input parameters.

        :param key_id: KMS key id to derive from
        :param label: The label
        :param context: The context
        :param mechanism: The KDF algorithm
        :param derivedkey_len: The requested derivedkey length
        :returns: The derived key
        """
        c_keyid = ctypes.c_longlong(key_id)
        c_label = ctypes.c_char_p(label)
        c_context = ctypes.c_char_p(context)
        c_mechanism = ctypes.c_char_p(mechanism.value.encode())
        c_derivedkey = ctypes.POINTER(ctypes.c_char)()
        c_derivedkey_len = ctypes.c_long(derivedkey_len)

        err = self._kms_api.escrypt_ecupki_client_deriveKey(
            c_keyid,
            c_label,
            c_context,
            c_mechanism,
            c_derivedkey_len,
            ctypes.byref(c_derivedkey),
        )

        if not self._client_lib.is_successful_statuscode(err):
            self._logger.error("KMS ECUPKI from key id failed")
            raise KmsKeyDerivationError(self._client_lib.get_error_message(err))

        derivedkey = c_derivedkey[: c_derivedkey_len.value]
        self._kms_api.escrypt_ecupki_client_free(c_derivedkey)

        return derivedkey # type: convert to bytes
