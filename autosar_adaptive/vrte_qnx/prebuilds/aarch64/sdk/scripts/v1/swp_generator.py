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
import json
import constants
import logging
import os
from pathlib import Path
from parsing import SwPkgWriter
from data_model import Block

logging.basicConfig(format='%(asctime)s,%(msecs)03d %(levelname)-8s [%(filename)s:%(lineno)d:%(funcName)s] %(message)s',
                    datefmt='%Y-%m-%d:%H:%M:%S',
                    level=logging.WARNING)


def config_file_to_args_list(config_file) -> list:
    """ Read configuration from file and return a list for argparse """

    args_list = []
    cfg_dict = json.loads(config_file.read())
    for key, value in cfg_dict.items():
        arg_name = f"--{key}".replace('_', '-')
        if arg_name != '--artefacts' and arg_name != '--dsl' and arg_name != '--pem':
            args_list.append(arg_name)
            args_list.append(str(value))
        elif arg_name == '--artefacts':
            for artefact in value:
                args_list.append('--artefact')
                args_list.append(str(artefact['value']))
                args_list.append(str(artefact.get('checksum', '')))
        elif arg_name == '--dsl':
            for dsl in value:
                args_list.append('--dsl')
                args_list.append(str(dsl['value']))
        elif arg_name == '--pem':
            args_list.append('--pem')
    return args_list


def sanitize_and_update_configuration(args) -> None:
    """
    Perform additional checks that cannot be performed by argparse
    and fetch additional data (e.g. environment variables)
    """

    # artefacts shall be files
    if args.artefact:
        for artefact in args.artefact:
            if not Path(artefact[0]).is_file():
                raise argparse.ArgumentError(None, f"{artefact[0]} is not a file")
            # also checksum shall be a file but only if provided
            if len(artefact[1]) != 0 and not Path(artefact[1]).is_file():
                raise argparse.ArgumentError(None, f"{artefact[2]} is not a file")

    if not Path(args.output).parent.is_absolute():
        args.output = Path.cwd().joinpath(args.output)

    # output folder shall be a directory
    if not Path(args.output).parent.is_dir():
        Path(args.output).parent.mkdir(parents=True, exist_ok=True)

    if not Path(args.output).parent.is_dir():
        raise argparse.ArgumentError(None, f"{Path(args.output).parent} is not a directory")

    if (not args.arxml_dir is None) and not Path(args.arxml_dir).parent.is_absolute():
        args.arxml_dir = Path.cwd().joinpath(args.arxml_dir)

    if (args.arxml_dir is None) or ((args.arxml_dir is not None) and (not Path(args.arxml_dir).is_dir())):
        raise argparse.ArgumentError(None, f"{args.arxml_dir} is not a directory")

    vrte_fs_cli_path = os.environ.get("VRTEB_FS_PROCESSOR_CLI_HOME")
    if not vrte_fs_cli_path:
        raise argparse.ArgumentError(None, "Environment variable VRTEB_FS_PROCESSOR_CLI_HOME is not set")
    vrte_fs_cli = Path(vrte_fs_cli_path).joinpath("vrte_fs")
    if not vrte_fs_cli.is_file():
        raise argparse.ArgumentError(None, f"{vrte_fs_cli} is not a file")
    args.vrte_fs_cli = vrte_fs_cli

    # all artefacts shall have a checksum if verification is on
    if args.artefact and str(args.verification).lower() == 'on':
        for artefact in args.artefact:
            if len(str(artefact[1])) == 0:
                msg = f"argument --verification: on and no checksum file for {artefact[0]}"
                raise argparse.ArgumentError(None, message=msg)

    if args.swpkg_name is None or str(args.swpkg_name).strip() == "":
        raise argparse.ArgumentError(None, f"A valid swpkg_name must be passed.")

    if args.dsl is None or args.dsl == []:
        raise argparse.ArgumentError(None, f"Atleast one DSL file must be passed.")

    # if local signature is off a certificate size shall be provided
    if str(args.local_signature).lower() == 'off':
        if args.certificate_size <= 0:
            raise argparse.ArgumentError(None, f"Certificate size is required if local signature is off")
        args.test_certificate_file = ''
    else:
        # ensure there is a certificate available in the StubSigner and set it
        from stub_signer import StubSigner
        certificate_file = StubSigner.certificates.get(constants.SignatureTypeMapping[args.signature_type], '')
        if args.pem:
            certificate_file = StubSigner.certificate_chains.get(constants.SignatureTypeMapping[args.signature_type], '')
        if len(certificate_file) == 0 or not Path(certificate_file).is_file():
            raise argparse.ArgumentError(None,
                                         f"Could not find a test certificate for {args.signature_type}")
        args.certificate_size = Path(certificate_file).stat().st_size
        args.test_certificate_file = certificate_file


def generate_artefacts_list(artefacts_arg) -> list:
    """ Creates the artefact list from argparse data checksum are treated as additional artefacts"""

    artefacts = []
    if not artefacts_arg:
        return artefacts

    for art in artefacts_arg:
        artefacts.append({'value': art[0]})
        if len(art[1]) != 0:
            artefacts.append({'value': art[1]})

    return artefacts


class ArtefactArgsValidator(argparse._AppendAction):

    def __call__(self, parser, namespace, values, option_string: None):
        artefact_name = Path(values[0]).name
        if len(values[1]) != 0 and Path(values[1]).name != f"{artefact_name}_checksum":
            msg = f"{values[1]} is an invalid name for the checksum file, the checksum file name shall be {artefact_name}_checksum"
            raise argparse.ArgumentError(self, msg)

        return super().__call__(parser, namespace, values, option_string)


class DSLArgsValidator(argparse._AppendAction):
    def __call__(self, parser, namespace, values, option_string: None):
        dsl_path = Path(values[0])
        if not dsl_path.is_file():
            msg = f"{dsl_path} is an invalid path for the ecucfgdsl file"
            raise argparse.ArgumentError(self, msg)

        return super().__call__(parser, namespace, dsl_path, option_string)


if __name__ == "__main__":

    logger = logging.getLogger(__name__)

    # parent parser for the (optional) configuration json file to be acquired first if present
    main_parser = argparse.ArgumentParser(description="Generate swpkg.bin with specified output path", add_help=False)
    main_parser.add_argument("--config-file", type=argparse.FileType('r'), help="Config file")
    main_args, _ = main_parser.parse_known_args()

    # child parser for all other arguments
    parser = argparse.ArgumentParser(parents=[main_parser])
    parser.add_argument("--container-format", type=str, choices=list(constants.ContainerFormatVersionMapping.keys()),
                        help="Container format version (only 0x306 supported)", required=True)
    parser.add_argument("--artefact", type=str, nargs=2, action=ArtefactArgsValidator,
                        metavar=('value', 'checksum [filename_checksum | empty str]'),
                        help="List of artefact files (e.g., artefact_0.tar) with optionally the checksum file")
    parser.add_argument("--certificate-size", type=int, default=0,
                        help="size of certificate in bytes to be included in the Security Block, "
                             "required if --local-signature is off")
    min_block_size = Block.SIZE_FIXED_FIELDS + Block.SIZE_DIGEST_FIELD + 1
    parser.add_argument("--block-size", type=int,
                        choices=range(min_block_size, 64536), metavar=f"[{min_block_size}-64535]",
                        default=768,
                        help="maximum data size for binary package generation")
    parser.add_argument("--hash-type", type=str, choices=list(constants.HashTypeMapping.keys()),
                        help="Hash algorithm to be used",
                        required=True)
    parser.add_argument("--signature-type", type=str, choices=list(constants.SignatureTypeMapping.keys()),
                        help="Signature type to be used",
                        required=True)
    parser.add_argument("--verification", type=str, choices=['on', 'off'], default="off",
                        help="Turn On/Off write verification")
    parser.add_argument("--verbose", action='store_true', help="Verbose flag")
    parser.add_argument("--estimated-speed", type=int, default=1000,
                        help="Estimated speed of operation "
                             "in kB/s, this gives indication how fast UCMS can perform update")
    parser.add_argument("--output", type=str, default="swpkg.bin", help="Output file name")
    parser.add_argument("--local-signature", type=str, choices=['on', 'off'], default="off",
                        help="When this is on a local stub signer is used")
    parser.add_argument("--dsl-scope", type=str, choices=['upd'], default="upd",
                        help="When this is on a local stub signer is used")
    parser.add_argument("--arxml-dir", type=str,
                        help="Path to the directory containing the arxml files.", required=True)
    parser.add_argument("--swpkg-name", type=str, help="SW Package name.", required=True)
    parser.add_argument("--dsl", type=str, nargs=1, action=DSLArgsValidator,
                        metavar='value',
                        help="List of absolute paths to ecucfgdsl files (e.g., upd.ecucfgdsl)")
    parser.add_argument("--corrupt-auth-block-crc", type=str, choices=['on', 'off'], default="off",
                        help="Turn On/Off corruption of auth block CRC")
    parser.add_argument("--pem",
                        help="Certificate in PEM format (single or chain)", action='store_true')

    # if the configuration file is provided transform it in argparse input before performing validation
    if main_args.config_file is not None:
        args_list = config_file_to_args_list(main_args.config_file)
        main_args.config_file.close()
        args = parser.parse_args(args_list)
    else:
        args = parser.parse_args()

    sanitize_and_update_configuration(args)

    # set logger level
    if args.verbose:
        logging.getLogger().setLevel(logging.DEBUG)

    artefacts_list = generate_artefacts_list(args.artefact)

    # collect artefacts info
    artefacts_info = []
    for artefact_file in artefacts_list:
        artefacts_info.append(
            {
                'name': Path(artefact_file['value']),
            }
        )
    # collect SW pkg info
    swp_info = {
        # hardcoded parameters
        'vendor_tag': constants.VendorTag.V0.value,
        'manifest_padding': 64000,
        'max_artefacts': 16,
        # parameters from configuration
        'container_format': constants.ContainerFormatVersionMapping[args.container_format],
        'manifest_json': Path(args.output).parent.joinpath(str(args.swpkg_name).lower()).joinpath(
            f"{str(args.dsl_scope).lower()}__{args.swpkg_name}_flatcfg.json"
        ),
        'manifest_flatc': Path(args.output).parent.joinpath(str(args.swpkg_name).lower()).joinpath(
            f"{str(args.dsl_scope).lower()}__{args.swpkg_name}_flatcfg.bin"
        ),
        'schema': Path(args.output).parent.joinpath(f"{str(args.dsl_scope).lower()}_flatcfg.fbs"),
        'block_size': args.block_size,
        'output': Path(args.output),
        'hash_type': constants.HashTypeMapping[args.hash_type],
        'signature_type': constants.SignatureTypeMapping[args.signature_type],
        'signature_size': constants.SignatureSize[
            constants.SignatureType(constants.SignatureTypeMapping[args.signature_type]).name].value,
        'certificate_size': args.certificate_size,
        'test_certificate_file': Path(args.test_certificate_file),
        'estimated_speed': args.estimated_speed * (10 ** 3),
        'local_signature': str(args.local_signature).lower(),
        'dsl_scope': str(args.dsl_scope).lower(),
        'arxml_dir': Path(args.arxml_dir),
        'swpkg_name': args.swpkg_name,
        'vrte_fs_cli': args.vrte_fs_cli,
        'corrupt_auth_block_crc': str(args.corrupt_auth_block_crc).lower(),
        'dsls': args.dsl if args.dsl is not None else [],
        'certificate_pem': args.pem
    }

    logger.debug(f"Artefacts data :\n{artefacts_info}\n")
    logger.debug(f"SW pkg data :\n{swp_info}\n")

    writer = SwPkgWriter(artefacts_info, swp_info)
    writer.generate_swpkg()
