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
import sys
import json
import filecmp
import logging
import pathlib
import numpy as np
from math import floor
from pathlib import Path
from typing import List, Dict, BinaryIO, Any
from data_model import BIT, BITEntry, AuthBlock, Block
from constants import CompressionType, CompressionFlag, HashType, HashSize, SignatureType, UpdateTypeMapping, CertFormat
from hash_factory import HashFactory
from vrtefs_manager import VrtefsManager
from manifest_validator import ManifestValidator
from sign_utils import validate_and_extract
from stub_signer import StubSigner
from os import getenv

logger = logging.getLogger(__name__)


class SwPkgWriter:
    SWPKG_IS_VALID = False

    def __init__(self, artefacts_info: List[Dict[str, Any]], swp_info: Dict[str, Any]):
        self.artefacts_info: List[Dict[str, Any]] = artefacts_info
        self.swp_info: Dict[str, Any] = swp_info
        self.fd: BinaryIO = open(self.swp_info['output'], 'w+b', buffering=0)

    def __del__(self):
        self.fd.close()
        if not self.SWPKG_IS_VALID:
            self.swp_info['output'].unlink(missing_ok=True)

    def _write_artefacts(self, auth_block: AuthBlock, bit: BIT) -> None:
        """ write the artefacts on disk (only file data) """
        # if there are no artefacts SW package ends at manifest allocated space
        if len(bit.entries) < 2:
            auth_block.set(TOTAL_SWP_SZ=auth_block.size + bit.size + self.swp_info['manifest_padding'])
            return

        # first offset is already available (manifest size is known)
        offset_artefact = bit.entries[1].fixed_fields.FIRST_BLOCK_OFFSET
        for idx, artefact in enumerate(self.artefacts_info):
            bit.entries[idx + 1].set(FIRST_BLOCK_OFFSET=offset_artefact)
            logger.debug(f"Writing artefact {artefact['name']}")
            with open(artefact['name'], 'rb') as fd:
                tot_bytes = self._write_artefact_data(fd, offset_artefact, bit.entries[idx + 1])
            offset_artefact += tot_bytes

        # Update AuthBlock TOTAL_SWP_SZ
        auth_block.set(TOTAL_SWP_SZ=offset_artefact)

    def _write_artefact_data(self, read_fd: BinaryIO, offset: int, bit_entry: BITEntry) -> int:
        """ write an artefact at a specific offset and updates also the corresponding BIT Entry """
        sequence_number = 0
        total_data_bytes = 0
        total_bytes = 0
        max_chunk_size = self.swp_info['block_size'] - Block.SIZE_FIXED_FIELDS - Block.SIZE_DIGEST_FIELD
        if max_chunk_size <= 0:
            raise RuntimeError(f"Block size is too small to store data")
        while True:
            # generate block and write artefact data
            block = Block(self.fd, offset)
            self.fd.seek(block.offset_data, os.SEEK_SET)
            read_chunk = read_fd.read(max_chunk_size)
            num_bytes_written = self.fd.write(read_chunk)
            if num_bytes_written != len(read_chunk):
                raise RuntimeError("Failed to write data on disk!")
            # fill and write fixed data
            block.set(BLOCK_TOT_SZ=(Block.SIZE_FIXED_FIELDS + num_bytes_written + Block.SIZE_DIGEST_FIELD))
            block.set(BLOCK_GROUP_NUMBER=bit_entry.fixed_fields.GROUP_ID)
            block.set(BLOCK_SEQUENCE_NUMBER=sequence_number)
            block.set(COMPRESSION_FLAG=CompressionFlag.NOT_COMPRESSED.value)
            bit_entry.blocks.append(block)
            logger.debug(f"Appended block with group {block.fixed_fields.BLOCK_GROUP_NUMBER}, "
                         f"offset {block.offset}, size {block.size} bytes "
                         f"and sequence {block.fixed_fields.BLOCK_SEQUENCE_NUMBER} "
                         f"to offset {bit_entry.fixed_fields.FIRST_BLOCK_OFFSET}")
            # increase sequence number and bytes counters
            offset += block.size
            total_bytes += block.size
            total_data_bytes += num_bytes_written
            sequence_number += 1
            if num_bytes_written < max_chunk_size:
                break

        bit_entry.set(GROUP_BLOCKS_TOT_SZ=total_bytes)
        bit_entry.set(GROUP_DATA_TOT_SZ=total_data_bytes)
        bit_entry.set(GROUP_BLOCKS_NUMBER=sequence_number)
        bit_entry.set(COMPRESSION_TYPE=CompressionType.NO_COMPRESSION.value)
        logger.debug(f"\nUpdated BIT Entry for group {bit_entry.fixed_fields.GROUP_ID} with:\n"
                     f"Total bytes: {total_bytes}\n"
                     f"Total data bytes: {total_data_bytes}\n"
                     f"Number of blocks in group: {sequence_number}\n"
                     f"Compression type: {bit_entry.fixed_fields.COMPRESSION_TYPE}\n")

        return total_bytes

    def _write_manifest(self, auth_block: AuthBlock, bit: BIT) -> None:
        """ write the manifest data on disk (only file data) """
        offset_manifest = bit.entries[0].fixed_fields.FIRST_BLOCK_OFFSET

        # check that manifest does not overflow allocated space
        manifest_max_size = self.swp_info['manifest_padding']
        if self.swp_info['manifest_flatc'].stat().st_size > manifest_max_size:
            raise RuntimeError(f"Manifest size exceed allocated space of {manifest_max_size} bytes")
        logger.debug("Writing manifest")
        with open(self.swp_info['manifest_flatc'], 'rb') as fd:
            bytes_written = self._write_artefact_data(fd, offset_manifest, bit.entries[0])

        # fill remaining space with 0 bytes
        offset_manifest_end = offset_manifest + bytes_written
        self.fd.seek(offset_manifest_end, os.SEEK_SET)
        self.fd.write(bytes(manifest_max_size - bytes_written))

        # create space for digests entries in all BIT Entries
        bit.allocate_entries_digests()

        logger.debug(auth_block)
        logger.debug(bit)
        for entry in bit.entries:
            logger.debug(entry)

    def _update_crc_and_hash(self, auth_block: AuthBlock, bit: BIT) -> None:
        """ updates all the CRC and hash fields of packets """
        crc_hasher = HashFactory(HashType.CRC32).get_hasher()
        hasher = HashFactory(HashType(self.swp_info['hash_type'])).get_hasher()

        for entry in bit.entries:
            # update crc and write 0 bytes in the last block digest
            idx = len(entry.blocks) - 1
            if idx < 0:
                continue
            entry.blocks[idx].set(CRC_VALUE=crc_hasher.hash(entry.blocks[idx].get_data_to_crc()))
            entry.blocks[idx].digest = bytes(entry.blocks[idx].SIZE_DIGEST_FIELD)
            logger.debug(
                f"Written last block digest to group {entry.fixed_fields.GROUP_ID}:\n"
                f"Block {idx} at offset {entry.blocks[idx].offset}\n"
                f"Block CRC: {entry.blocks[idx].fixed_fields.CRC_VALUE}\n"
                f"Block digest length {len(entry.blocks[idx].digest)} bytes\n"
                f"Block digest: \n{entry.blocks[idx].digest.hex()}\n")

            # update all other blocks and update their crc
            idx -= 1
            while idx >= 0:
                entry.blocks[idx].set(CRC_VALUE=crc_hasher.hash(entry.blocks[idx].get_data_to_crc()))
                entry.blocks[idx].digest = hasher.hash(entry.blocks[idx + 1].pack_fixed_data() +
                                                       entry.blocks[idx + 1].digest +
                                                       entry.blocks[idx + 1].read_data())
                logger.debug(
                    f"Written digest to group {entry.fixed_fields.GROUP_ID}:\n"
                    f"Block {idx} at offset {entry.blocks[idx].offset}\n"
                    f"Block size: {entry.blocks[idx].size} bytes\n"
                    f"Block CRC: {entry.blocks[idx].fixed_fields.CRC_VALUE}\n"
                    f"Block digest length {len(entry.blocks[idx].digest)} bytes\n"
                    f"Block digest: \n{entry.blocks[idx].digest.hex()}\n")
                idx -= 1

            # update bit entry (bit entries have no CRC)
            entry.digest = hasher.hash(entry.blocks[0].pack_fixed_data() +
                                       entry.blocks[0].digest +
                                       entry.blocks[0].read_data())
            logger.debug(f"Written digest for BIT Entry of group: {entry.fixed_fields.GROUP_ID}\n"
                         f"BIT Entry digest length: {len(entry.digest)} bytes\n"
                         f"BIT Entry first digest: \n{entry.digest.hex()}\n"
                         f"BIT Entry digests list length: {len(entry.digests_list)}\n"
                         f"BIT Entry digests indexes length: {len(entry.digests_indexes)}\n")

            # populate digests list
            logger.debug(f"Writing digests list for BIT Entry of group: {entry.fixed_fields.GROUP_ID}:")
            for i, index in enumerate(entry.digests_indexes):
                entry.digests_list[i] = entry.blocks[index].digest
                logger.debug(f"Copied digest of block {index} to digests_list at position {i}")

        # recompute bit crc and fill digest with 0
        bit.set(CRC_VALUE=crc_hasher.hash(bit.get_data_to_crc()))
        bit.digest = bytes(bit.SIZE_DIGEST_FIELD)
        logger.debug(f"Updated BIT CRC and digest:\n"
                     f"BIT CRC: {bit.fixed_fields.CRC_VALUE}\n"
                     f"BIT digest length: {len(bit.digest)} bytes\n"
                     f"BIT digest: \n{bit.digest.hex()}\n")

        # recompute auth block crc and build digest for auth block
        if self.swp_info.get('corrupt_auth_block_crc', 'off') == 'on':
            # Corrupt the auth block CRC by XORing with 0xFFFFFFFF
            correct_crc = crc_hasher.hash(auth_block.get_data_to_crc())
            corrupted_crc = correct_crc ^ 0xFFFFFFFF
            auth_block.set(BLOCK_CHECKSUM=corrupted_crc)
        else:
            # Compute the correct CRC
            auth_block.set(BLOCK_CHECKSUM=crc_hasher.hash(auth_block.get_data_to_crc()))

        data_to_hash = b''
        for idx, entry in enumerate(bit.entries):
            entry_data = entry.pack_fixed_data() + entry.digest + entry.pack_digests_list_and_indexes()
            data_to_hash += entry_data
        data_to_digest = bit.pack_fixed_data() + bit.digest + data_to_hash

        remaining_bytes = self.swp_info["block_size"] - len(data_to_digest)
        data_to_digest += bytes(remaining_bytes)

        auth_block.digest = hasher.hash(data_to_digest)

        logger.debug(
            f"Updated AuthBlock CRC and digest:\n"
            f"AuthBlock CRC: {auth_block.fixed_fields.BLOCK_CHECKSUM}\n"
            f"AuthBlock digest length: {len(auth_block.digest)} bytes\n"
            f"AuthBlock digest:\n{auth_block.digest.hex()}\n"
        )

    def _sign(self, auth_block: AuthBlock) -> None:
        """ sign the SW package """
        hasher = HashFactory(HashType(self.swp_info['hash_type'])).get_hasher()
        signature_digest = hasher.hash(
            auth_block.pack_fixed_data() + auth_block.digest)

        # local signature for test
        if self.swp_info['local_signature'] == 'on':
            with open(self.swp_info['test_certificate_file'], 'rb') as fd:
                certificate_data = fd.read()

            cert_format: CertFormat = CertFormat.Der
            if self.swp_info['certificate_pem']:
                cert_format = CertFormat.Pem

            stub_signer = StubSigner(SignatureType(self.swp_info['signature_type']),
                                     HashType(self.swp_info['hash_type']), cert_format)
            logger.debug(f"Built digest for signature:\n"
                         f"Signature digest length: {len(signature_digest)} bytes\n"
                         f"Signature digest:\n{signature_digest.hex()}\n")
            signature = stub_signer.sign(signature_digest)
        # remote signature
        else:
            digest_file = self.swp_info['output'].parent.joinpath('digest.bin')
            signature_file = self.swp_info['output'].parent.joinpath('signature.der')
            certificate_file = self.swp_info['output'].parent.joinpath('leaf_certificate.der')

            cert_format: CertFormat = CertFormat.Der
            if self.swp_info['certificate_pem']:
                cert_format = CertFormat.Pem
                certificate_file = self.swp_info['output'].parent.joinpath('certificate_chain.pem')

            # create digest to be used by remote signature infrastructure and sys.exit without producing swpkg
            if not digest_file.is_file() and not signature_file.is_file() and not certificate_file.is_file():
                with open(digest_file, 'wb') as fd:
                    # write digest trimmed to hash type size
                    fd.write(signature_digest[:HashSize[HashType(self.swp_info['hash_type']).name].value])
                logger.debug(f"Digest file produced: {digest_file}")
                sys.exit(0)
            # if a signature and certificate are available use them to build the swpkg
            elif signature_file.is_file() and certificate_file.is_file():
                # remove the digest if present since it has already been used
                digest_file.unlink(missing_ok=True)
                with open(signature_file, 'rb') as fd:
                    signature_der = fd.read()
                signature_file.unlink()
                with open(certificate_file, 'rb') as fd:
                    certificate_data = fd.read()
                certificate_file.unlink()

                signature, valid = validate_and_extract(signature_der, SignatureType(self.swp_info['signature_type']))
                if not valid:
                    raise RuntimeError("Invalid signature")
            else:
                raise RuntimeError(f"Undefined state during remote signature process, "
                                   f"ensure {signature_file} and {certificate_file} are available")

            if len(certificate_data) != self.swp_info['certificate_size']:
                raise RuntimeError(f"Expected certificate size is {self.swp_info['certificate_size']}, "
                                   f"actual size is {len(certificate_data)}")

            # check if signature is valid
            verifier = StubSigner(SignatureType(self.swp_info['signature_type']), HashType(self.swp_info['hash_type']),
                                  cert_format)

            if not verifier.verify(signature, signature_digest, certificate_data, cert_format):
                raise RuntimeError("Provided signature and certificate could not not verify Auth block digest!")

        auth_block.security_block_data = signature + certificate_data
        logger.debug(f"Updated Security block:\n"
                     f"Security block length {len(auth_block.security_block_data)} bytes\n"
                     f"Signature size: {auth_block.size_signature} bytes\n"
                     f"Signature data length: {len(signature)} bytes\n"
                     f"Signature data:\n{signature.hex()}\n")

    def _write_metadata(self, auth_block: AuthBlock, bit: BIT) -> None:
        """ write on disk all the data that is not an artefact (e.g. fixed data, hashes, signature...) """
        auth_block.write_fixed_fields()
        auth_block.write_digest()
        auth_block.write_security_block_data()
        bit.write_fixed_fields()
        bit.write_digest()
        for entry in bit.entries:
            entry.write_fixed_fields()
            entry.write_digest()
            entry.write_digests_list_and_indexes()
            entry.write_fixed_fields_of_blocks()
            entry.write_digest_of_blocks()

    def generate_swpkg(self) -> None:
        """ entrypoint """

        vrtefs_manager = VrtefsManager(self.swp_info, self.artefacts_info)
        vrtefs_manager.generate_json_manifest()

        manifest_validator = ManifestValidator(self.swp_info, self.artefacts_info)
        manifest_as_dict, self.artefacts_info = manifest_validator.validate()

        auth_block: AuthBlock = AuthBlock(self.fd, self.swp_info)
        bit: BIT = BIT(
            self.fd,
            auth_block.size,
            self.swp_info['block_size'],
            len(self.artefacts_info),
            UpdateTypeMapping[manifest_as_dict['SWCluster'][0]['updateType']],
            self.swp_info['manifest_padding']
        )

        self._write_artefacts(auth_block, bit)

        vrtefs_manager.generate_vrtefs_update_file(manifest_as_dict, auth_block, bit)
        vrtefs_manager.generate_updated_bin_and_json_manifests()

        self._write_manifest(auth_block, bit)
        self._update_crc_and_hash(auth_block, bit)
        self._sign(auth_block)
        self._write_metadata(auth_block, bit)

        self.SWPKG_IS_VALID = True


def _is_binary_data(data: bytes, block_size=512) -> bool:
    block = data[:block_size]
    if b'\0' in block:
        return True
    text_characters = bytearray({7, 8, 9, 10, 12, 13, 27} | set(range(0x20, 0x100)) - {0x7f})
    return bool(block.translate(None, text_characters))


class SwPkgReader:

    def __init__(self, fd: BinaryIO, json_config: Path):
        self.fd: BinaryIO = fd
        with open(json_config, 'r') as config_fd:
            self.config_data: Dict[str, Any] = json.load(config_fd)
        self.output_folder: Path = Path(self.config_data['output']).parent
        self.original_json_manifest_path: Path = Path(f"{self.output_folder}").joinpath(
            self.config_data["swpkg_name"]).joinpath(
            f"original_{self.config_data['dsl_scope']}__{self.config_data['swpkg_name']}_flatcfg.json")
        self.enriched_json_manifest_path: Path = Path(self.output_folder, self.config_data["swpkg_name"],
                                                      f"{self.config_data['dsl_scope']}__{self.config_data['swpkg_name']}_flatcfg.json")
        self.enriched_json_manifes_copy_path = Path(self.output_folder, self.config_data["swpkg_name"],
                                                    f"{self.enriched_json_manifest_path.stem}_copy.json")
        self.enriched_flatc_manifest_path: Path = Path(self.output_folder, self.config_data["swpkg_name"],
                                                       f"{self.enriched_json_manifest_path.stem}.bin")
        self.enriched_flatc_manifest_copy_path = Path(self.output_folder, self.config_data["swpkg_name"],
                                                      f"{self.enriched_json_manifes_copy_path.stem}.bin")
        self.extracted_flatc_manifest_path: Path = Path(self.output_folder, self.config_data["swpkg_name"],
                                                        f"{self.enriched_json_manifest_path.stem}_extracted.bin")
        self.extracted_certificate_path = Path(self.output_folder, 'extracted_leaf_certificate.der')
        self.extracted_certificate_chain_path = Path(self.output_folder, 'extracted_certificate_chain.pem')
        self.properties_file = Path(self.output_folder, "update.properties")
        with open(self.original_json_manifest_path, 'r') as man_fd:
            manifest_data = json.load(man_fd)

        if manifest_data['SWPackage'][0]['actionType'] != "Remove":
            self.artefacts_info = manifest_data['Artefact']
        else:
            self.artefacts_info = []

        self.vrte_fs_cli_path = getenv("VRTEB_FS_PROCESSOR_CLI_HOME")

        if (not Path(self.properties_file) is None) and (not Path(self.properties_file).is_absolute()):
            self.properties_file = Path.cwd().joinpath(self.properties_file)

        # load swpkg blocks
        auth_block = AuthBlock(self.fd, dict())
        auth_block.read_fixed_fields()
        auth_block.read_digest()
        auth_block.read_security_block_data()
        self.auth_block: AuthBlock = auth_block
        bit = BIT(self.fd, self.auth_block.size, 0, 0, 0, 0)
        bit.read_fixed_fields()
        # if action is remove artefact list is empty
        bit.read_and_populate_all_entries()
        self.bit: BIT = bit

    @staticmethod
    def _block_crc(block: Block) -> int:
        crc_hasher = HashFactory(HashType.CRC32).get_hasher()
        crc_data = block.pack_fixed_data(['CRC_VALUE']) + block.read_data()
        logger.debug(f"CRC data for Block {block.fixed_fields.BLOCK_SEQUENCE_NUMBER} "
                     f" at group {block.fixed_fields.BLOCK_GROUP_NUMBER}"
                     f" (fixed fields + artefact data): \n"
                     f"{crc_data.hex()}\n")
        return crc_hasher.hash(crc_data)

    @staticmethod
    def _bit_crc(bit: BIT) -> int:
        crc_hasher = HashFactory(HashType.CRC32).get_hasher()
        crc_data = bit.pack_fixed_data(['CRC_VALUE'])
        logger.debug(f"BIT tot size: {bit.fixed_fields.BLOCK_TOT_SZ}")
        logger.debug(f"CRC data for BIT fixed fields: \n"
                     f"{crc_data.hex()}\n")

        total_entry_crc_data = b''
        for idx, entry in enumerate(bit.entries):
            entry_crc_data = entry.pack_fixed_data() + entry.digest + entry.pack_digests_list_and_indexes()
            logger.debug(f"CRC data for BIT Entry {idx}: \n"
                         f"{entry_crc_data.hex()}\n")
            total_entry_crc_data += entry_crc_data

        zero_bytes = bit.fixed_fields.BLOCK_TOT_SZ - bit.SIZE_FIXED_FIELDS - bit.SIZE_DIGEST_FIELD - len(
            total_entry_crc_data)

        crc_data += total_entry_crc_data + bytes(zero_bytes)

        logger.debug(f"CRC data for BIT (fixed fields + entries table data): \n"
                     f"{crc_data.hex()}\n")
        return crc_hasher.hash(crc_data)

    @staticmethod
    def _auth_block_crc(auth_block: AuthBlock) -> int:
        crc_hasher = HashFactory(HashType.CRC32).get_hasher()
        crc_data = auth_block.pack_fixed_data(['BLOCK_CHECKSUM'])
        logger.debug(f"CRC data for AuthBlock: \n"
                     f"{crc_data.hex()}\n")
        return crc_hasher.hash(crc_data)

    def _extract_artefact_at_idx(self, bit_entry_idx: int, out_file_path: Path) -> None:
        if bit_entry_idx >= len(self.bit.entries):
            raise RuntimeError(
                f"Cannot extract artifacts from BIT entry {bit_entry_idx + 1}, BIT has {len(self.bit.entries)} entries")
        bit_entry = self.bit.entries[bit_entry_idx]
        with open(out_file_path, "wb") as out_fd:
            for idx, block in enumerate(bit_entry.blocks):
                logger.debug(
                    f"Processing block {idx} at offset {block.offset} from BITEntry {bit_entry.fixed_fields.GROUP_ID}")
                data = block.read_data()
                written_bytes = out_fd.write(data)
                if written_bytes != len(data):
                    raise RuntimeError(f"Error while writing artefact {out_file_path} to disk!")

    def _compare_files(self, original: Path, extracted: Path) -> bool:
        if filecmp.cmp(extracted, original, shallow=False):
            return True
        logger.error(f"{original} and {extracted} are different")
        return False

    def check_crc(self) -> bool:
        """ recompute all CRCs and compares them with ones stored in swpkg """
        if self.auth_block.fixed_fields.BLOCK_CHECKSUM != self._auth_block_crc(self.auth_block):
            logger.error("Auth Block CRC is different from recomputed value")
            return False
        if self.bit.fixed_fields.CRC_VALUE != self._bit_crc(self.bit):
            logger.error("BIT CRC is different from recomputed value")
            return False
        for entry in self.bit.entries:
            for block in entry.blocks:
                if block.fixed_fields.CRC_VALUE != self._block_crc(block):
                    logger.error(f"CRC from block {block.fixed_fields.BLOCK_SEQUENCE_NUMBER} at group "
                                 f"{block.fixed_fields.BLOCK_GROUP_NUMBER} is different from recomputed value!")
                    return False
        return True

    def check_digests_in_bit_entries(self) -> bool:
        """
        find which digests shall be contained in each BIT entry and verify
        they match with digests stored in entries blocks
        """
        # get the number of BIT entries (this is equal to the number of stored artefacts + manifest)
        num_bit_entries = len(self.bit.entries)
        if num_bit_entries != self.bit.fixed_fields.PADDING_BYTES:
            logger.error(f"Number of BIT entries is different from the one stored in BIT header: "
                         f"{num_bit_entries} != {self.bit.fixed_fields.PADDING_BYTES}")
            return False
        if self.config_data['block_size'] != self.bit.fixed_fields.BLOCK_TOT_SZ:
            logger.error(f"Block size in configuration is different from the one stored in BIT header: "
                         f"{self.config_data['block_size']} != {self.bit.fixed_fields.BLOCK_TOT_SZ}")
            return False
        # get the fixed size of BIT
        bit_fixed_size = BIT.SIZE_FIXED_FIELDS + BIT.SIZE_DIGEST_FIELD
        bit_entry_fixed_size = BITEntry.SIZE_FIXED_FIELDS + BITEntry.SIZE_DIGEST_FIELD
        # compute max number of digests that can be stored in BIT
        reserved_bit_space = bit_fixed_size + (bit_entry_fixed_size * self.bit.fixed_fields.PADDING_BYTES)
        if self.bit.fixed_fields.BLOCK_TOT_SZ < reserved_bit_space:
            logger.error(f"BIT size is below minimum required size: "
                         f"{self.bit.fixed_fields.BLOCK_TOT_SZ} < {reserved_bit_space}")
            return False
        max_digest_num = floor(
            (self.bit.fixed_fields.BLOCK_TOT_SZ - reserved_bit_space) /
            (BITEntry.SIZE_DIGEST_FIELD + BITEntry.SIZE_DIGEST_INDEX_ENTRY)
        )
        logger.debug(f"Max number of digests that can be stored in BIT: {max_digest_num}")
        # get the total number of blocks in swpkg
        tot_blocks = 0
        for idx, entry in enumerate(self.bit.entries):
            tot_blocks += entry.fixed_fields.GROUP_BLOCKS_NUMBER
            logger.debug(f"BIT entry {idx} has {entry.fixed_fields.GROUP_BLOCKS_NUMBER} blocks")
        logger.debug(f"Total number of blocks in swpkg: {tot_blocks}")

        for idx, entry in enumerate(self.bit.entries):
            # equally divide digests between artefacts
            num_assigned_digests = floor(entry.fixed_fields.GROUP_BLOCKS_NUMBER / tot_blocks * max_digest_num)
            # compute the indexes of blocks for which a digest needs to be stored
            digest_indexes_list = np.linspace(0, entry.fixed_fields.GROUP_BLOCKS_NUMBER - 1, num_assigned_digests,
                                              dtype=int).tolist()
            set_digests_indexes = set(digest_indexes_list)

            # remove duplicates, translate unique digests indexes at the beginning of the list and copy last index entry
            # to the remaining list space
            if len(set_digests_indexes) != len(digest_indexes_list):
                unique_indexes_list = list(set_digests_indexes)
                unique_indexes_list.sort()
                for i in range(len(unique_indexes_list)):
                    digest_indexes_list[i] = unique_indexes_list[i]
                for i in range(len(unique_indexes_list), len(digest_indexes_list)):
                    digest_indexes_list[i] = unique_indexes_list[-1]

            if digest_indexes_list != entry.digests_indexes:
                logger.error(f"Indexes of blocks for which a digest shall be stored in BIT entry {idx} "
                             f"are different from the ones stored in BIT entry")
                return False
            if len(entry.digests_list) != len(entry.digests_indexes):
                logger.error(f"Length of digests list in BIT entry {idx} is different from the one of indexes")
                return False
            # check if digests in bit are equal to corresponding block digests:
            for i, digest in enumerate(entry.digests_list):
                if digest != entry.blocks[entry.digests_indexes[i]].digest:
                    logger.error(f"Digest of block {entry.digests_indexes[i]} at group {entry.fixed_fields.GROUP_ID} "
                                 f"does not match with stored digest")
                    return False

        return True

    def check_signature(self) -> bool:
        """ check sw pkg signature """
        from stub_signer import StubSigner
        hash_type = HashType(self.auth_block.fixed_fields.BLOCK_HASH_TYPE)
        logger.debug(f"Hash type: {hash_type.name}")
        hasher = HashFactory(hash_type).get_hasher()
        signature = self.auth_block.security_block_data[:self.auth_block.fixed_fields.BLOCK_SIGNATURE_SZ]
        logger.debug(f"signature size: {self.auth_block.fixed_fields.BLOCK_SIGNATURE_SZ}\n"
                     f"Auth block digest:\n{self.auth_block.digest.hex()}\n")
        signature_digest = hasher.hash(self.auth_block.pack_fixed_data() + self.auth_block.digest)
        logger.debug(f"Recomputed digest for signature:\n{signature_digest.hex()}\n")
        certificate_data = self.auth_block.security_block_data[self.auth_block.size_signature:]

        if _is_binary_data(certificate_data, block_size=len(certificate_data)):
            cert_format = CertFormat.Der
            with open(self.extracted_certificate_path, 'wb') as fd:
                fd.write(certificate_data)
        else:
            cert_format = CertFormat.Pem
            with open(self.extracted_certificate_chain_path, 'wb') as fd:
                fd.write(certificate_data)

        stub_signer = StubSigner(SignatureType[self.config_data["signature_type"]], hash_type, cert_format)
        return stub_signer.verify(signature=signature, digest=signature_digest, certificate_data=certificate_data,
                                  format=cert_format)

    def compare_extracted_manifest_enriched_manifest(self) -> bool:
        """ compares the enriched manifest extracted from swpkg with the one produced in the output folder """
        return self._compare_files(self.extracted_flatc_manifest_path, self.enriched_flatc_manifest_path)

    def _get_original_artefacts_path(self) -> List[str]:
        """ gets artefacts to be packed from configuration """
        original_artefacts = []
        # if action is remove artefact list is empty
        artefacts_list = self.config_data.get('artefacts', [])
        for artefact in artefacts_list:
            original_artefacts.append(artefact['value'])
            if 'checksum' in artefact:
                original_artefacts.append(artefact['checksum'])
        return original_artefacts

    def compare_artefacts(self) -> bool:
        """ compares extracted artefacts with the original ones (from config_json)"""
        original_artefacts = self._get_original_artefacts_path()
        for artefact_path in original_artefacts:
            extracted_artefact = self.output_folder.joinpath(Path(artefact_path).name)
            if not extracted_artefact.is_file():
                logger.error(f"Could not find expected artefact {extracted_artefact}")
                return False
            if not self._compare_files(Path(artefact_path), extracted_artefact):
                return False
        return True

    def verify_manifest_updated_data(self) -> bool:
        """ compare updated manifest fields with the properties of extracted artefact """
        with open(self.original_json_manifest_path, 'r') as fd:
            original_manifest_data = json.load(fd)

        if original_manifest_data['SWPackage'][0]['actionType'] != "Remove":
            artefacts_data = original_manifest_data['Artefact']
        else:
            artefacts_data = []

        original_uncompressed_sizes = []
        for artefact_info in artefacts_data:
            original_uncompressed_size = artefact_info.get('uncompressedSize', None)
            original_uncompressed_sizes.append(original_uncompressed_size)
            logger.debug(
                f"compressed size in original manifest: {original_uncompressed_size}")

        with open(self.enriched_json_manifest_path, 'r') as fd:
            manifest_data = json.load(fd)

        if manifest_data['SWPackage'][0]['actionType'] != "Remove":
            artefacts_data = manifest_data['Artefact']
        else:
            artefacts_data = []

        compressed_sw_package_size = manifest_data['SWPackage'][0]['compressedSoftwarePackageSize']
        uncompressed_sw_cluster_size = manifest_data['SWPackage'][0]['uncompressedSoftwareClusterSize']
        estimated_duration = manifest_data['SWPackage'][0]['estimatedDurationOfOperation']

        original_artefacts = self._get_original_artefacts_path()
        tot_size = 0
        for artefact_path in original_artefacts:
            art_size = Path(artefact_path).stat().st_size
            for idx, artefact_info in enumerate(artefacts_data):
                if artefact_info['name'] == Path(artefact_path).name:
                    if art_size != artefact_info['compressedSize']:
                        logger.error(
                            f"{artefact_info['name']} Compressed size in updated manifest "
                            f"{artefact_info['compressedSize']} do not match disk size: {art_size}!")
                        return False
                    # if original uncompressed size is 0, it means that the artefact is not compressed
                    # and the swp generator shall update the field with the actual size
                    if original_uncompressed_sizes[idx] is None:
                        if art_size != artefact_info['uncompressedSize']:
                            logger.error(
                                f"{artefact_info['name']} Uncompressed size in updated manifest "
                                f"{artefact_info['uncompressedSize']} do not match disk size: {art_size}!")
                            return False
                        tot_size += art_size
                    else:
                        tot_size += artefact_info['uncompressedSize']
                    logger.debug(
                        f"{artefact_info['name']} uncompressed size on manifest: "
                        f"{artefact_info['uncompressedSize']}, compressed size on manifest: "
                        f"{artefact_info['compressedSize']}, size on disk {art_size}")
        if uncompressed_sw_cluster_size != tot_size:
            logger.error(f"Uncompressed sw cluster size do not match with sum of artefacts sizes, "
                         f"uncompressed sw cluster size: {uncompressed_sw_cluster_size}, "
                         f"sum of artefacts sizes {tot_size}")
            return False
        swpkg_size = self.fd.seek(0, os.SEEK_END)
        if compressed_sw_package_size != swpkg_size:
            logger.error(f"Compressed sw pkg size: {compressed_sw_package_size} "
                         f"do not match with size of swpkg on disk: {swpkg_size}")
            return False
        if int(estimated_duration) != round(tot_size / (int(self.config_data['estimated_speed']) * (10 ** 3))):
            logger.error(f"Estimated duration value is wrong!")
            return False
        return True

    def extract_swpkg(self) -> bool:
        """ extract all swpkg including manifest """
        if not self.original_json_manifest_path.is_file():
            logger.error("Could not extract sw package, no manifest data! please load manifest")
            return False

        # extract manifest, bit entry 0
        logger.debug("##### Extracting Manifest #####")
        self._extract_artefact_at_idx(0, self.extracted_flatc_manifest_path)

        # extract all other artefacts
        for i in range(1, len(self.bit.entries)):
            artifact_name = self.artefacts_info[i - 1]['name']
            logger.debug(f"##### Extracting Artefact {i}: {artifact_name} #####")
            self._extract_artefact_at_idx(i, self.output_folder.joinpath(artifact_name))
        return True

    def cleanup(self) -> None:
        """ cleanup produced files """
        if self.extracted_certificate_path.is_file():
            self.extracted_certificate_path.unlink()
        if self.extracted_flatc_manifest_path.is_file():
            self.extracted_flatc_manifest_path.unlink()
        if self.enriched_json_manifes_copy_path.is_file():
            self.enriched_json_manifes_copy_path.unlink()
        if self.enriched_flatc_manifest_copy_path.is_file():
            self.enriched_flatc_manifest_copy_path.unlink()
        # cleanup extracted artefacts
        for i in range(1, len(self.bit.entries)):
            artifact_name = self.artefacts_info[i - 1]['name']
            if self.output_folder.joinpath(artifact_name).is_file():
                self.output_folder.joinpath(artifact_name).unlink()
