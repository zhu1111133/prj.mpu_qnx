import os
import argparse
import json
import swp
from collections import defaultdict
from gensignature import SignatureGen as SEC
from pathlib import Path
import de_compress
import magic


###############################################################################

MANIFEST_BUFFER_SZ = 200
file_type = defaultdict(lambda: 'None')                 #lambda : 0x00 => return 0x00 if regular file. => Anything other than the specified types
file_type['application/zip'] = 'Zip'                    #compressed ordinary ? to be defined zip not taken into consideration in de_compress.py
file_type['application/zlib'] = 'Zlib'                  #compressed ordinary ? to be defined
file_type['application/gzip'] = 'Gzip'                  #compressed ordinary ? to be defined
file_type['application/x-tar'] = 'Tar'                  # TAR file
file_type['application/x-xz'] = 'Xz'                    # compressed TAR (.tar.xz)


compress_method = defaultdict(lambda: 'Error')
compress_method['compressChunks'] = True
compress_method['compressWhole'] = False

def detect_file_type(file_path):
    detector = magic.Magic(mime=True)
    return detector.from_file(file_path)


def config_file_to_args_list(config_file) -> list:
    ''' Read configuration from file and return a list for argparse '''

    args_list = []
    cfg_dict = json.loads(config_file.read())
    for key, value in cfg_dict.items():
        arg_name = f"--{key}".replace('_','-')
        if arg_name != '--artefacts' and arg_name != '--dsl':
            args_list.append(arg_name)
            args_list.append(str(value))
        elif arg_name == '--artefacts':
            for artefact in value:
                args_list.append('--artefact')
                args_list.append(str(artefact['value']))
                args_list.append(str(artefact.get('method', '')))
                args_list.append(str(artefact.get('checksum', '')))
        elif arg_name == '--dsl':            
            for dsl in value:
                print("===="+str(dsl['value']))
                args_list.append('--dsl')
                args_list.append(str(dsl['value']))
    return args_list


def additional_checks(args) -> None:
    ''' Perform additional checks that cannot be performed by argparse '''

    if not Path(args.arxml_dir).is_dir():
        raise argparse.ArgumentError(None, f"{args.arxml_dir} is not a folder")
    
    if not Path(os.getenv("VRTEB_FS_PROCESSOR_CLI_HOME"), "vrte_fs").is_file():
        raise argparse.ArgumentError(None, f"Could not find vrte_fs in {os.getenv('VRTEB_FS_PROCESSOR_CLI_HOME')}")

    # manifest data, manifest schema and artefacts shall be files
    if args.artefact:
        for artefact in args.artefact:
            if not Path(artefact[0]).is_file():
                raise argparse.ArgumentError(None, f"{artefact[0]} is not a file")
            # also checksum shall be a file but only if provided
            if len(artefact[2]) != 0 and not Path(artefact[2]).is_file():
                raise argparse.ArgumentError(None, f"{artefact[2]} is not a file")

    # key_store shall be a directory
    if not Path(args.key_store).is_dir():
        raise argparse.ArgumentError(None, f"{args.key_store} is not a directory")

    # all artefacts shall have a checksum if verification is on
    if args.artefact and str(args.verification).lower() == 'on':
        for artefact in args.artefact:
            if len(str(artefact[2])) == 0:
                msg=f"argument --verification: on and no checksum file for {artefact[0]}"
                raise argparse.ArgumentError(None, message=msg)


def generate_artefacts_list(artefacts_arg) -> list:
    ''' Creates the artefact list from argparse data '''

    artefacts_list = []
    if not artefacts_arg:
        return artefacts_list
    
    for artefact in artefacts_arg:
        artefacts_list.append({'value':artefact[0], 'method':artefact[1]})   
        if len(artefact[2]) != 0:
            artefacts_list.append({'value':artefact[2], 'method':artefact[1]})
    
    return artefacts_list


class DSLArgsValidator(argparse._AppendAction):
    def __call__(self, parser, namespace, values, option_string: None):
        dsl_path = Path(values[0])
        if not dsl_path.is_file():
            msg = f"{dsl_path} is an invalid path for the ecucfgdsl file"
            raise argparse.ArgumentError(self, msg)

        return super().__call__(parser, namespace, dsl_path, option_string)

class ArtefactArgsValidator(argparse._AppendAction):
    COMPRESSION_METHODS = ['compressChunks', 'compressWhole']
    def __call__(self, parser, namespace, values, option_string: None):
        artefact_name = Path(values[0]).name
        # if no compression method is specified default to compressWhole
        if len(values[1]) == 0:
            values[1] = self.COMPRESSION_METHODS[1]
        # if no recognized compression method is specified rise an error
        if values[1] not in self.COMPRESSION_METHODS:
            msg=f"invalid choice {values[1]}, allowed options are: {str(self.COMPRESSION_METHODS)}"
            raise argparse.ArgumentError(self, msg)
        # ensure checksum is provided with the correct naming convention
        if len(values[2]) != 0 and Path(values[2]).name != f"{artefact_name}_checksum":
            msg=f"{values[2]} is an invalid name for the checksum file, the checksum file name shall be {artefact_name}_checksum"
            raise argparse.ArgumentError(self, msg)
        
        return super().__call__(parser, namespace, values, option_string)


if __name__ == "__main__":

    # parent parser for the (optional) configuration json file to be acquired first if present
    main_parser = argparse.ArgumentParser(description="Generate swpkg.bin with specified output path", add_help=False)
    main_parser.add_argument("--config-file", type=argparse.FileType('r'), help="Config file")
    main_args, _ = main_parser.parse_known_args()

    # child parser for all other arguments
    parser = argparse.ArgumentParser(parents=[main_parser])
    parser.add_argument("--container-format", type=str, choices=['0x0106', '0x0104', '0x0102'], help="Container format version (0x01xx), only 0x0106 supported", required=True)          #container format argument, must be 106
    parser.add_argument("--artefact", type=str, nargs=3, action=ArtefactArgsValidator, 
                        metavar=('value', f'method {str(ArtefactArgsValidator.COMPRESSION_METHODS)}', 'checksum [filename_checksum | empty str]'), 
                        help="List of artefact files (e.g., artefact_0.tar) with their type of compression, and optionally the checksum file")
    parser.add_argument("--compress", type=str, choices=['zlib', 'none'], default="none", help="specify compression algorithm (Available : zlib)")
    parser.add_argument("--key-store", type=str, default=".", help="Path to the keystore, directory containing .der files")
    parser.add_argument("--block-size", type=int, choices=range(1, 64536), metavar="[1-64535]", default=768, help="maximum data size for binary package generation")                  #max at 64536, whole block with sig, ... or only data ?
    parser.add_argument("--verification", type=str, choices=['on', 'off'], default="off", help="Turn On/Off write verification")
    parser.add_argument("--verbose", action='store_true' , help="Verbose flag")
    parser.add_argument("--estimated-speed", type=int, default=1000, help="Estimated speed of operation (In kB/s, this gives indication how fast UCMS can perform update)")
    parser.add_argument("--output", type=str, default="swpkg.bin", help="Output file name")
    parser.add_argument("--flatc-path", type=str, default="flatc", help="Flatbuffer compiler")
    parser.add_argument("--arxml-dir", type=str, required=True, help="Folder containing the arxml files")
    parser.add_argument("--swpkg-name", type=str, required=True, help="SW Package name")
    parser.add_argument("--dsl-scope", choices=["upd", "ucms"], default="upd", help="Scope of dsl file.")
    parser.add_argument("--dsl", type=str, nargs=1, action=DSLArgsValidator, 
                        metavar=('value'), 
                        help="List of absolute paths of dsl files")

    # if the configuration file is provided transform it in argparse input before performing validation
    if main_args.config_file is not None:
        args_list = config_file_to_args_list(main_args.config_file)
        main_args.config_file.close()
        args = parser.parse_args(args_list)
    else:
        args = parser.parse_args()
    
    additional_checks(args)

    artefacts_list = generate_artefacts_list(args.artefact)

    #######################################################
    # Prepare artefact dictionary

    artefact_data = []
    for artefact_file in artefacts_list:
        artefact_data.append(
            {'data_kwargs': {'value': artefact_file['value']},
             'name' :os.path.basename(artefact_file['value']), 
             'max_data_size': args.block_size, 
             'type' : file_type[detect_file_type(artefact_file['value'])], 
             'method' : compress_method[artefact_file['method']]
             }
        )
    swp_data = {
        'data_kwargs': {'value': ''}, 
        'max_data_size': args.block_size, 
        'method' : compress_method['compressWhole']
        }              #To unify processing for all blocks. Later, provider is none

    ##############################################################################
    # security + compression

    sec        = SEC()
    signer     = swp.UCM.signer_factory (sec,
                                         swp.UCM.SignTypeDefinitions.RSA2048,
                                         args.key_store)
    verifier   = swp.UCM.verifier_factory  (sec,
                                            swp.UCM.SignTypeDefinitions.RSA2048,
                                            args.key_store)
    hasher_map = swp.UCM.hasher_map_factory(sec)
    compressor = swp.UCM.initialize_compressor(de_compress.Compress)

    ###############################################################################
    # create software package

    swpkg = swp.UCM(hasher_map = hasher_map, compressor = compressor)
    spec = {
        'tag': {
            'CFV': int(args.container_format, 16),
            'VTAG': 0,
            'BHT': swp.UCM.HashTypeDefinitions.SHA256.value                                     ## 0 = SHA256
        },
        'swp_data': swp_data,
        'swp_schema': '',
        'artefact': artefact_data,
        'algorithm': {'none': 0, 'zlib': 1}[args.compress],
        'estimatedRate': args.estimated_speed * (10**3),
        'arxml_dir': args.arxml_dir,
        'swpkg_name': args.swpkg_name,
        'dsl_scope': args.dsl_scope,
        'vrte_fs_cli': Path(os.getenv("VRTEB_FS_PROCESSOR_CLI_HOME"), "vrte_fs"),
        'dsls': args.dsl if not args.dsl is None else []
    }

    # create output directory if not exists
    Path(args.output).parent.mkdir(parents=True, exist_ok=True)
    
    swpkg.generate(spec, args.key_store, args.output, signer, verifier, MANIFEST_BUFFER_SZ) 
