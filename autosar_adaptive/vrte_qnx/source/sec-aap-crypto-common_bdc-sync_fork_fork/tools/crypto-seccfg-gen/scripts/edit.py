import importlib
import sys
import os
import crypto_provider
import keystore
import argparse

from dataclass_crypto_provider import CryptoProvider
from dataclass_keyslot import KeySlot


def main():
    parser = argparse.ArgumentParser(
        description="Edit crypto configuration.",
    )
    parser.add_argument(
        "script_path",
        help="Path to the python script to execute",
        type=str,
    )
    parser.add_argument(
        "-c",
        "--config-dir",
        help="Path to the configuration directory",
        type=str,
        required=True,
    )
    parser.add_argument(
        "-o",
        "--output-dir",
        help="Path to the directory where to write the configuration",
        type=str,
    )
    parser.add_argument(
        "-i",
        "--in-place",
        help="Write configuration in place",
        action="store_true",
    )
    parser.add_argument(
        "-w",
        "--write",
        help="Update the configuration after executing the script",
        action="store_true",
    )
    args = parser.parse_args()

    if args.write:
        if not args.in_place and args.output_dir is None:
            print("error: -w is active but -i or -o is missing")
            sys.exit(1)
    else:
        if args.in_place or args.output_dir is not None:
            print("error: -i and -o have no effect if -w is not active")
            sys.exit(1)

    # make the path absolute
    script_path = os.path.abspath(args.script_path)

    # decode crypto_provider
    crypto_provider_mappings = crypto_provider.decode(args.config_dir)

    crypto_providers = {}
    for cp in crypto_provider_mappings.mappings:
        new_cp = CryptoProvider()
        new_cp.name = cp.name.decode()
        new_cp.instance_specifiers = []
        for ispec in cp.instanceSpecifiers:
            new_cp.instance_specifiers.append(ispec.decode())
        crypto_providers[new_cp.name] = new_cp

    # decode keystore
    kstore = keystore.KeyStore()
    kstore.decode(args.config_dir)

    keyslots = {}
    for i in range(len(kstore.keyslots_ro)):
        v = KeySlot()
        v.convert_from(kstore.keyslots_ro[i], kstore.keyslots_rw[i])
        keyslots[v.path] = v

    # add the script's directory to the module search path
    sys.path.append(os.path.dirname(script_path))
    # get module name from script path
    mod_name = os.path.splitext(os.path.basename(script_path))[0]
    # import module and run it
    importlib.import_module(mod_name).run(crypto_providers, keyslots)

    # write the updated config to disk
    if args.write:
        for i in range(len(kstore.keyslots_ro)):
            new_ks = keyslots[kstore.keyslots_ro[i].path.decode()]
            new_ks.convert_to(kstore.keyslots_ro[i], kstore.keyslots_rw[i])

        out_dir = args.output_dir
        if args.in_place:
            out_dir = args.config_dir

        crypto_provider.encode(out_dir, crypto_provider_mappings)
        kstore.encode(out_dir)


if __name__ == "__main__":
    main()
