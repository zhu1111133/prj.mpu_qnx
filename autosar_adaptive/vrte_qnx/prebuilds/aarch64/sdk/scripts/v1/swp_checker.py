#!/usr/bin/python3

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

import argparse
import logging
from pathlib import Path
from parsing import SwPkgReader
from os import getenv


logging.basicConfig(format='%(asctime)s,%(msecs)03d %(levelname)-8s [%(filename)s:%(lineno)d:%(funcName)s] %(message)s',
                    datefmt='%Y-%m-%d:%H:%M:%S',
                    level=logging.INFO)

if __name__ == "__main__":
    logger = logging.getLogger(__name__)

    parser = argparse.ArgumentParser(
        description="Analyze the provided swpkg.bin file")
    parser.add_argument('-i', '--swpkg', type=str, help="SW pkg .bin file", required=True)
    parser.add_argument('-c', '--config', type=str, help="SW pkg config file", required=True)
    parser.add_argument("--verbose", action='store_true', help="Verbose flag")

    args = parser.parse_args()

    if args.verbose:
        logging.getLogger().setLevel(logging.DEBUG)

    if not Path(args.config).is_file():
        raise RuntimeError(f"Could not find {args.config}")

    if not Path(args.swpkg).is_file():
        raise RuntimeError(f"Could not find {args.swpkg}")

    vrte_fs_cli_path = getenv("VRTEB_FS_PROCESSOR_CLI_HOME")
    if vrte_fs_cli_path and not Path(vrte_fs_cli_path).joinpath("vrte_fs").is_file():
        raise argparse.ArgumentError(None, f"{Path(vrte_fs_cli_path).joinpath('vrte_fs')} is not a file")

    with open(args.swpkg, 'rb') as fd:
        swpkg_parser = SwPkgReader(fd, Path(args.config))
        logger.info(swpkg_parser.auth_block)
        logger.info(swpkg_parser.bit)
        if not swpkg_parser.extract_swpkg():
            raise RuntimeError("Could not extract swpkg")
        for entry in swpkg_parser.bit.entries:
            logger.info(entry)
            for block in entry.blocks:
                logger.info(block)

        if not swpkg_parser.compare_extracted_manifest_enriched_manifest():
            raise RuntimeError("Packed manifest is different from enriched manifest!")

        if not swpkg_parser.compare_artefacts():
            raise RuntimeError("Packed and original artefacts are different!")

        if not swpkg_parser.verify_manifest_updated_data():
            raise RuntimeError("Manifest sizes are wrong!")

        if not swpkg_parser.check_crc():
            raise RuntimeError("CRCs are wrong!")

        if not swpkg_parser.check_signature():
            raise RuntimeError("Signature verification failed!")

        if not swpkg_parser.check_digests_in_bit_entries():
            raise RuntimeError("Digests in BIT entries are wrong!")

        swpkg_parser.cleanup()

