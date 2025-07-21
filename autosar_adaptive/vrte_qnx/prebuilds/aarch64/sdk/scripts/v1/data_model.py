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

import os
from typing import BinaryIO, List, NamedTuple
from constants import RecordId, CompressionType, CompressionAlgo
import struct
import numpy as np
from abc import ABC
from math import floor
import logging

logger = logging.getLogger(__name__)


class BlockCommon(ABC):
    FORMAT_STR: str = ''
    SIZE_DIGEST_FIELD: int = 64

    class FixedFields(NamedTuple):
        pass

    def __init__(self, fd: BinaryIO) -> None:
        self.offset: int = 0
        self.offset_hash: int = 0
        self.fd: BinaryIO = fd
        self.fixed_fields = self.FixedFields
        self.digest: bytes = bytes(self.SIZE_DIGEST_FIELD)

    def __str__(self) -> str:
        header_str = f"###### {self.__class__.__name__} ######\n"
        fixed_fields_str = f"{self.fixed_fields} with format string: {self.FORMAT_STR}\n"
        offset_str = f"Offset: {self.offset}\n"
        offset_hash_str = f"offset hash: {self.offset_hash}\n"
        size_hash_str = (f"size hash field: {self.SIZE_DIGEST_FIELD} bytes\n"
                         f"length of hash data: {len(self.digest)} bytes\n"
                         f"hash data: \n{self.digest.hex()}\n")
        size_fixed_fields_str = f"size fixed fields: {struct.calcsize(self.FORMAT_STR)} bytes\n"
        return f"{header_str}{fixed_fields_str}{offset_str}{offset_hash_str}{size_fixed_fields_str}{size_hash_str}"

    def set(self, **kwargs) -> None:
        self.fixed_fields = self.fixed_fields._replace(**kwargs)

    def read_fixed_fields(self) -> int:
        self.fd.seek(self.offset, os.SEEK_SET)
        data = bytearray(self.fd.read(struct.calcsize(self.FORMAT_STR)))
        self.fixed_fields = self.FixedFields._make(struct.unpack(self.FORMAT_STR, data))
        return len(data)

    def pack_fixed_data(self, excluded: List = None) -> bytes:
        if excluded is None:
            excluded = []
        values = []
        format_str = self.FORMAT_STR[0]
        for idx, name in enumerate(self.fixed_fields._asdict()):
            if name not in excluded:
                values.append(getattr(self.fixed_fields, name))
                format_str += self.FORMAT_STR[idx + 1]

        return struct.pack(format_str, *values)

    def write_fixed_fields(self) -> int:
        logger.debug(f"Writing fixed fields at offset {self.offset}")
        data = self.pack_fixed_data()
        self.fd.seek(self.offset, os.SEEK_SET)
        written_bytes = self.fd.write(data)
        if written_bytes != len(data):
            raise RuntimeError("Failed to write fixed data to disk!")
        return written_bytes

    def write_digest(self) -> int:
        logger.debug(f"Writing {len(self.digest)} hash bytes at offset {self.offset_hash}")
        self.fd.seek(self.offset_hash, os.SEEK_SET)
        written_bytes = self.fd.write(self.digest)
        if written_bytes != len(self.digest):
            raise RuntimeError("Error while writing hash on disk!")
        return written_bytes

    def read_digest(self) -> int:
        logger.debug(f"Reading {len(self.digest)} hash bytes at offset {self.offset_hash}")
        self.fd.seek(self.offset_hash, os.SEEK_SET)
        self.digest = self.fd.read(self.SIZE_DIGEST_FIELD)
        if self.SIZE_DIGEST_FIELD != len(self.digest):
            raise RuntimeError("Error while reading hash from disk!")
        return len(self.digest)


class Block(BlockCommon):
    class FixedFields(NamedTuple):
        BLOCK_TOT_SZ: int
        BLOCK_GROUP_NUMBER: int
        BLOCK_SEQUENCE_NUMBER: int
        CRC_VALUE: int
        COMPRESSION_FLAG: int
        PADDING_BYTES: int

    FORMAT_STR: str = '!QLLLHH'
    SIZE_FIXED_FIELDS: int = struct.calcsize(FORMAT_STR)

    def __init__(self, fd: BinaryIO, offset: int) -> None:
        super().__init__(fd)
        self.fixed_fields = self.FixedFields(0, 0, 0, 0, 0, 0)
        self.offset: int = offset
        self.offset_hash: int = self.offset + self.SIZE_FIXED_FIELDS
        self.offset_data: int = self.offset_hash + self.SIZE_DIGEST_FIELD

    def __str__(self) -> str:
        offset_data_str = f"offset data: {self.offset_data}\n"
        size_str = f"size: {self.size}\n"
        size_data_str = f"size data: {self.size_data}\n"
        return f"{super().__str__()}{offset_data_str}{size_str}{size_data_str}"

    @property
    def size(self) -> int:
        if self.fixed_fields.BLOCK_TOT_SZ <= 0:
            raise RuntimeError("Block size is not set!")
        return self.fixed_fields.BLOCK_TOT_SZ

    @property
    def size_data(self) -> int:
        return self.size - self.SIZE_DIGEST_FIELD - self.SIZE_FIXED_FIELDS

    def read_data(self) -> bytes:
        self.fd.seek(self.offset_data, os.SEEK_SET)
        read_bytes = self.fd.read(self.size_data)
        if self.size_data != len(read_bytes):
            raise RuntimeError(f"Failed to read block {self.fixed_fields.BLOCK_SEQUENCE_NUMBER} "
                               f"of group {self.fixed_fields.BLOCK_GROUP_NUMBER} from disk!")
        return read_bytes

    def get_data_to_crc(self) -> bytes:
        return self.pack_fixed_data(['CRC_VALUE']) + self.read_data()


class AuthBlock(BlockCommon):
    class FixedFields(NamedTuple):
        TOTAL_SWP_SZ: int
        CONTAINER_FORMAT_VERSION: int
        AUTHENTICATION_TAG_SZ: int
        VENDOR_TAG: int
        BLOCK_HASH_TYPE: int
        BLOCK_SIGNATURE_SZ: int
        BLOCK_CHECKSUM: int
        UNUSED: int
        SECURITY_DATA_PADDING: int

    FORMAT_STR: str = '!QLLLHHLLQ'
    SIZE_FIXED_FIELDS: int = struct.calcsize(FORMAT_STR)

    def __init__(self, fd: BinaryIO, swp_info: dict) -> None:
        super().__init__(fd)
        self.fixed_fields = self.FixedFields(0, 0, 0, 0, 0, 0, 0, 0, 0)
        self.offset_hash: int = self.offset + AuthBlock.SIZE_FIXED_FIELDS
        self.security_block_data: bytes = b''
        self.set(CONTAINER_FORMAT_VERSION=swp_info.get('container_format', 0))
        self.set(VENDOR_TAG=swp_info.get('vendor_tag', 0))
        self.set(BLOCK_HASH_TYPE=swp_info.get('hash_type', 0))
        self.set(BLOCK_SIGNATURE_SZ=swp_info.get('signature_size', 0))
        # define security block size
        # SECURITY_BLOCK is composed as follows, in this order:
        # Signature of the hash of all fixed size fields of AuthBlock + hash field
        # Certificate in plain text
        cert_size = swp_info.get('certificate_size', 0)
        if self.fixed_fields.BLOCK_SIGNATURE_SZ == 0 or cert_size == 0:
            self.set(AUTHENTICATION_TAG_SZ=0)
        else:
            sec_block_size = self.fixed_fields.BLOCK_SIGNATURE_SZ + cert_size
            self.set(
                AUTHENTICATION_TAG_SZ=(AuthBlock.SIZE_FIXED_FIELDS + AuthBlock.SIZE_DIGEST_FIELD + sec_block_size))

    def __str__(self) -> str:
        offset_security_block_str = f"offset security block: {self.offset_security_block}\n"
        size_str = f"size: {self.size} bytes\n"
        size_signature_str = f"size signature: {self.size_signature} bytes\n"
        size_security_block_str = (f"size security block: {self.size_security_block} bytes\n"
                                   f"length of security block data: {len(self.security_block_data)} bytes\n"
                                   f"security block data: \n{self.security_block_data.hex()}\n")
        return (f"{super().__str__()}{offset_security_block_str}{size_str}"
                f"{size_signature_str}{size_security_block_str}")

    @property
    def size(self) -> int:
        if self.fixed_fields.AUTHENTICATION_TAG_SZ == 0:
            raise RuntimeError(f"AUTHENTICATION_TAG_SZ is not set!")
        return self.fixed_fields.AUTHENTICATION_TAG_SZ

    @property
    def size_signature(self) -> int:
        if self.fixed_fields.BLOCK_SIGNATURE_SZ == 0:
            raise RuntimeError(f"BLOCK_SIGNATURE_SZ is not set!")
        return self.fixed_fields.BLOCK_SIGNATURE_SZ

    @property
    def size_security_block(self) -> int:
        return self.size - AuthBlock.SIZE_FIXED_FIELDS - AuthBlock.SIZE_DIGEST_FIELD

    @property
    def offset_security_block(self) -> int:
        return self.offset_hash + AuthBlock.SIZE_DIGEST_FIELD

    def get_data_to_crc(self) -> bytes:
        fixed_data = self.pack_fixed_data(['BLOCK_CHECKSUM'])
        return fixed_data

    def write_security_block_data(self) -> int:
        logger.debug(
            f"Writing {len(self.security_block_data)} security block bytes at offset {self.offset_security_block}")
        self.fd.seek(self.offset_security_block, os.SEEK_SET)
        written_bytes = self.fd.write(self.security_block_data)
        if written_bytes != len(self.security_block_data):
            raise RuntimeError("Error while writing security block on disk!")
        return written_bytes

    def read_security_block_data(self) -> None:
        logger.debug(f"Reading {self.size_security_block} security block bytes at offset {self.offset_security_block}")
        self.fd.seek(self.offset_security_block, os.SEEK_SET)
        self.security_block_data = self.fd.read(self.size_security_block)
        if self.size_security_block != len(self.security_block_data):
            raise RuntimeError("Error while reading security block from disk!")


class BITEntry(BlockCommon):
    class FixedFields(NamedTuple):
        FIRST_BLOCK_OFFSET: int
        GROUP_BLOCKS_TOT_SZ: int
        GROUP_DATA_TOT_SZ: int
        GROUP_BLOCKS_NUMBER: int
        GROUP_ID: int
        RECORD_ID: int
        ADDRESS_SZ: int
        COMPRESSION_TYPE: int
        COMPRESSION_ALGO: int
        DIGESTS_NUMBER: int

    FORMAT_STR: str = '!QQQQLHHHHL'
    FORMAT_STR_DIGEST_INDEX: str = '!L'
    SIZE_FIXED_FIELDS: int = struct.calcsize(FORMAT_STR)
    SIZE_DIGEST_INDEX_ENTRY: int = struct.calcsize(FORMAT_STR_DIGEST_INDEX)

    def __init__(self, fd: BinaryIO) -> None:
        super().__init__(fd)
        self.fixed_fields = self.FixedFields(0, 0, 0, 0, 0, 0, 0, 0, 0, 0)
        self.blocks: List[Block] = list()
        # variable size data to be packed
        self.digests_list: List[bytes] = list()
        self.digests_indexes: List[int] = list()

    def __str__(self) -> str:
        digests_to_show = 3
        num_blocks_str = f"num blocks: {len(self.blocks)}\n"
        offset_hash_list_str = f"offset digests list: {self.offset_hash_list}\n"
        offset_hash_indexes_str = f"offset digests_indexes: {self.offset_hash_indexes}\n"
        num_digests_str = f"size digest list: {len(self.digests_list)}\n"
        num_digests_indexes_str = f"size digests_indexes list: {len(self.digests_indexes)}\n"
        if len(self.digests_list) > digests_to_show:
            sampled_digests = self.digests_list[:digests_to_show]
        else:
            sampled_digests = self.digests_list
        digests_list_str = (f"First {len(sampled_digests)} digest(s) in Digests List:\n"
                            f"{[digest.hex() for digest in sampled_digests]}\n")
        digests_indexes_str = f"Digests Indexes: \n{self.digests_indexes}\n"
        return (f"{super().__str__()}{num_blocks_str}{offset_hash_list_str}{offset_hash_indexes_str}"
                f"{num_digests_str}{num_digests_indexes_str}{digests_list_str}{digests_indexes_str}")

    @property
    def size(self) -> int:
        return self.SIZE_FIXED_FIELDS + self.SIZE_DIGEST_FIELD + (
                self.fixed_fields.DIGESTS_NUMBER * self.SIZE_DIGEST_FIELD) + (
                self.fixed_fields.DIGESTS_NUMBER * self.SIZE_DIGEST_INDEX_ENTRY)

    @property
    def offset_hash(self) -> int:
        if self.offset == 0:
            raise RuntimeError("Offset is not set!")
        return self.offset + self.SIZE_FIXED_FIELDS

    @offset_hash.setter
    def offset_hash(self, value: int) -> None:
        self._offset_hash = value

    @property
    def offset_hash_list(self) -> int:
        return self.offset_hash + self.SIZE_DIGEST_FIELD

    @property
    def offset_hash_indexes(self) -> int:
        return self.offset_hash_list + (self.SIZE_DIGEST_FIELD * self.fixed_fields.DIGESTS_NUMBER)

    def init_digests_list_and_indexes(self, max_digests_in_bit: int, tot_blocks_in_artefacts: int) -> None:
        if max_digests_in_bit == 0:
            assigned_digests = 0
        else:
            assigned_digests = floor(
                self.fixed_fields.GROUP_BLOCKS_NUMBER / tot_blocks_in_artefacts * max_digests_in_bit
            )
        self.set(DIGESTS_NUMBER=assigned_digests)
        self.digests_list = [bytes(self.SIZE_DIGEST_FIELD) for _ in range(self.fixed_fields.DIGESTS_NUMBER)]
        # compute the indexes of blocks for which a digest needs to be stored
        self.digests_indexes = np.linspace(
            0,
            self.fixed_fields.GROUP_BLOCKS_NUMBER - 1,
            self.fixed_fields.DIGESTS_NUMBER,
            dtype=int
        ).tolist()
        if len(self.digests_list) != len(self.digests_indexes):
            raise RuntimeError("Error while initializing digests list and indexes!")

        digests_indexes_set = set(self.digests_indexes)
        # if there are duplicates in the indexes list, squeeze the indexes at the beginning of the list
        # and then repeat the last index until the end of the list
        if len(digests_indexes_set) != len(self.digests_indexes):
            unique_indexes = list(digests_indexes_set)
            unique_indexes.sort()
            for i in range(len(unique_indexes)):
                self.digests_indexes[i] = unique_indexes[i]
            for i in range(len(unique_indexes), len(self.digests_indexes)):
                self.digests_indexes[i] = unique_indexes[-1]

    def pack_digests_list_and_indexes(self) -> bytes:
        digest_data = b''
        for entry in self.digests_list:
            digest_data += entry
        for entry in self.digests_indexes:
            digest_data += struct.pack(self.FORMAT_STR_DIGEST_INDEX, entry)
        return digest_data

    def write_digests_list_and_indexes(self) -> int:
        logger.debug(f"Writing digests list and indexes at offset {self.offset_hash_list}")
        self.fd.seek(self.offset_hash_list, os.SEEK_SET)
        written_bytes = self.fd.write(self.pack_digests_list_and_indexes())
        if written_bytes != self.size - self.SIZE_FIXED_FIELDS - self.SIZE_DIGEST_FIELD:
            raise RuntimeError(f"Error while writing digest data for group {self.fixed_fields.GROUP_ID}")
        return written_bytes

    def read_digests_list_and_indexes(self) -> int:
        tot_read_bytes = 0
        logger.debug(f"Reading {self.fixed_fields.DIGESTS_NUMBER} digests list at offset {self.offset_hash_list}")
        self.fd.seek(self.offset_hash_list, os.SEEK_SET)
        for i in range(self.fixed_fields.DIGESTS_NUMBER):
            digest_entry = self.fd.read(self.SIZE_DIGEST_FIELD)
            self.digests_list.append(digest_entry)
            tot_read_bytes += len(digest_entry)
        if self.fixed_fields.DIGESTS_NUMBER != len(self.digests_list):
            raise RuntimeError("Error while reading digests list from disk!")
        logger.debug(f"Reading {self.fixed_fields.DIGESTS_NUMBER} digests indexes at offset {self.offset_hash_indexes}")
        self.fd.seek(self.offset_hash_indexes, os.SEEK_SET)
        for i in range(self.fixed_fields.DIGESTS_NUMBER):
            data = self.fd.read(self.SIZE_DIGEST_INDEX_ENTRY)
            self.digests_indexes.append(struct.unpack(self.FORMAT_STR_DIGEST_INDEX, data)[0])
            tot_read_bytes += len(data)
        if self.fixed_fields.DIGESTS_NUMBER != len(self.digests_indexes):
            raise RuntimeError("Error while reading digests indexes list from disk!")
        return tot_read_bytes

    def write_fixed_fields_of_blocks(self) -> int:
        return sum([block.write_fixed_fields() for block in self.blocks])

    def write_digest_of_blocks(self) -> int:
        return sum([block.write_digest() for block in self.blocks])

    def populate_blocks(self) -> None:
        if self.fixed_fields.GROUP_BLOCKS_NUMBER == 0:
            raise RuntimeError(f"BIT Entry of group {self.fixed_fields.GROUP_ID} has no blocks!")
        offset = self.fixed_fields.FIRST_BLOCK_OFFSET
        for i in range(self.fixed_fields.GROUP_BLOCKS_NUMBER):
            block = Block(self.fd, offset)
            block.read_fixed_fields()
            block.read_digest()
            self.blocks.append(block)
            offset += block.size


class BIT(Block):

    def __init__(self, fd: BinaryIO, offset: int, block_size: int, num_artefacts: int, update_type: int,
                 manifest_padding: int) -> None:

        if offset < 0 or block_size < 0 or num_artefacts < 0 or update_type < 0 or manifest_padding < 0:
            raise RuntimeError("Invalid input parameters for BIT!")

        super().__init__(fd, offset)
        self.entries: List[BITEntry] = list()

        self.set(BLOCK_GROUP_NUMBER=0)
        self.set(BLOCK_SEQUENCE_NUMBER=0)  # bit is stored in a single block
        self.set(COMPRESSION_FLAG=0)  # bit has no compression
        # total size of bit is the block size received in input
        self.set(BLOCK_TOT_SZ=block_size)
        # set num entries for BIT at the moment this is stored in Block header PADDING_BYTES
        # this will be changed when BIT will have a dedicated header
        self.set(PADDING_BYTES=num_artefacts + 1)
        # create BIT entry for manifest, it is always the first one
        manifest_entry = BITEntry(self.fd)
        manifest_entry.set(FIRST_BLOCK_OFFSET=offset + block_size)
        manifest_entry.set(GROUP_ID=1)  # BIT is group 0 manifest is group 1
        manifest_entry.set(RECORD_ID=RecordId.UCM_SOFTWARE_MANIFEST.value)
        manifest_entry.set(ADDRESS_SZ=0)  # not used
        manifest_entry.set(COMPRESSION_TYPE=CompressionType.NO_COMPRESSION.value)  # No compression for the manifest
        manifest_entry.set(COMPRESSION_ALGO=CompressionAlgo.NONE.value)
        self.entries.append(manifest_entry)
        # append entries for all other artefacts
        for i in range(num_artefacts):
            entry = BITEntry(self.fd)
            entry.set(FIRST_BLOCK_OFFSET=0)
            entry.set(GROUP_ID=i + 2)
            entry.set(RECORD_ID=update_type)
            entry.set(ADDRESS_SZ=0)  # not used
            entry.set(COMPRESSION_TYPE=CompressionType.NO_COMPRESSION.value)
            entry.set(COMPRESSION_ALGO=CompressionAlgo.NONE.value)
            self.entries.append(entry)

        # reserve manifest space if there is at least on artefact to be written
        if num_artefacts > 0:
            offset_first_artefact = self.entries[0].fixed_fields.FIRST_BLOCK_OFFSET + manifest_padding
            self.entries[1].set(FIRST_BLOCK_OFFSET=offset_first_artefact)

    def __str__(self) -> str:
        num_entries_str = f"num entries: {self.fixed_fields.PADDING_BYTES}\n"
        return f"{super().__str__()}{num_entries_str}"

    def min_bit_size(self) -> int:
        """ Return the minimum size required for the BIT """
        bit_fixed_size = self.SIZE_FIXED_FIELDS + self.SIZE_DIGEST_FIELD
        # each entry has a fixed size and shall contain at least one digest
        entries_fixed_size = self.fixed_fields.PADDING_BYTES * (BITEntry.SIZE_FIXED_FIELDS + BITEntry.SIZE_DIGEST_FIELD)
        return bit_fixed_size + entries_fixed_size

    def max_digests(self) -> int:
        """ Calculate max digests that can be allocated to BIT Entries"""
        if self.size < self.min_bit_size():
            raise RuntimeError(f"Block size is too small to allocate required digests for BIT Entries! "
                               f"set the block size at least to {self.min_bit_size()} bytes")
        return floor(
            (self.size - self.min_bit_size()) /
            (BITEntry.SIZE_DIGEST_FIELD + BITEntry.SIZE_DIGEST_INDEX_ENTRY)
        )

    def num_all_blocks(self) -> int:
        """ Return sum of all blocks per each artifact including manifest """
        return sum([entry.fixed_fields.GROUP_BLOCKS_NUMBER for entry in self.entries])

    def allocate_entries_digests(self) -> None:
        """ Allocate digests in each BIT Entry and update entries offsets"""
        for idx, entry in enumerate(self.entries):
            entry.init_digests_list_and_indexes(self.max_digests(), self.num_all_blocks())
            if idx == 0:
                entry.offset = self.offset_data
            else:
                entry.offset = self.entries[idx - 1].offset + self.entries[idx - 1].size

    def read_and_populate_all_entries(self) -> None:
        """ Read all BIT Entries from disk """
        self.entries = list()
        for i in range(self.fixed_fields.PADDING_BYTES):
            entry = BITEntry(self.fd)
            if i == 0:
                entry.offset = self.offset_data
            else:
                entry.offset = self.entries[i - 1].offset + self.entries[i - 1].size
            entry.read_fixed_fields()
            entry.read_digest()
            entry.read_digests_list_and_indexes()
            entry.populate_blocks()
            self.entries.append(entry)

    def get_data_to_crc(self) -> bytes:
        fixed_data = self.pack_fixed_data(['CRC_VALUE'])

        entry_data = b''
        for entry in self.entries:
            entry_data += entry.pack_fixed_data()
            entry_data += entry.digest
            entry_data += entry.pack_digests_list_and_indexes()

        zero_bytes = self.fixed_fields.BLOCK_TOT_SZ - self.SIZE_FIXED_FIELDS - self.SIZE_DIGEST_FIELD - len(entry_data)

        data_to_crc = fixed_data + entry_data
        if zero_bytes > 0:
            data_to_crc += bytes(zero_bytes)

        return data_to_crc
