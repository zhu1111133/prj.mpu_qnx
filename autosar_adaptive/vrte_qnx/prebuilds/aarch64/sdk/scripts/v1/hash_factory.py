## =============================================================================
## Copyright (c) 2024 by ETAS GmbH. All rights reserved.
##
## The reproduction, distribution and utilization of this document as well as
## the communication of its contents to others without explicit authorization
## is prohibited. Offenders will be held liable for the payment of damages.
##
## All rights reserved in the event of the grant of a patent,
## utility model or design.
## =============================================================================

from abc import ABC, abstractmethod
from constants import HashType
import binascii
from cryptography.hazmat.primitives import hashes
from cryptography.hazmat.backends import default_backend
import logging

logger = logging.getLogger(__name__)


class HashCommon(ABC):

    @abstractmethod
    def hash(self, data):
        pass


class CRC32(HashCommon):

    def hash(self, data: bytes) -> int:
        return binascii.crc32(data)


class SHA256(HashCommon):

    def hash(self, data: bytes) -> bytes:
        hasher = hashes.Hash(hashes.SHA256(), backend=default_backend())
        hasher.update(data)
        # pad with 0 up to fixed digest size (64 bytes)
        return hasher.finalize() + bytes(32)


class HashFactory:
    hashers = {
        HashType.CRC32.value: CRC32(),
        HashType.SHA256.value: SHA256(),
    }

    def __init__(self, hash_type: HashType):
        if hash_type.value not in self.hashers.keys():
            raise RuntimeError(f"Hash type {hash_type.name} not supported!")
        self.hash_type = hash_type

    def get_hasher(self) -> HashCommon:
        return self.hashers[self.hash_type.value]
