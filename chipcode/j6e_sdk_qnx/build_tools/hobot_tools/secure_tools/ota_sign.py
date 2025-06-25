#!/usr/bin/env python3

import os
import json
import sys
import getopt
import logging
from cryptography.hazmat.primitives.asymmetric import padding
from cryptography.hazmat.backends import default_backend
from cryptography.hazmat.primitives.serialization import load_pem_private_key
from cryptography.hazmat.primitives import hashes
from parse_env import env_setup


class ota_sign():
    def __init__(self, ota_conf="${OTA_CONFIG_FILE}"):
        ota_conf = os.path.expandvars(ota_conf)
        if not os.path.isfile(ota_conf):
            logging.error(f"ota config file {ota_conf} not exits")
            sys.exit(-1)

        with open(ota_conf, "r") as f:
            conf = json.load(f)

        self.env = env_setup(conf["config"])
        with open(self.env["sign_key"], 'rb') as f:
            key_data = f.read()
            self.pkey = load_pem_private_key(key_data,
                                             password=None,
                                             backend=default_backend())

    def sign_pkg(self, pkg):
        with open(pkg, 'rb') as f:
            pkg_data = f.read()

        signature = self.pkey.sign(pkg_data,
                                   padding.PKCS1v15(),
                                   hashes.SHA256())
        sigh_file = os.path.join(os.path.dirname(
            pkg), os.path.basename(pkg).split('.')[0] + '.signature')

        with open(sigh_file, "wb") as signature_file:
            signature_file.write(signature)

    def __call__(self, ota_pkg):
        self.sign_pkg(ota_pkg)


def usage():
    print("Usage: ota_sign.py -f <ota_pkg_file>")


def main(argv):
    try:
        opts, args = getopt.getopt(argv[1:], "hf:", ["help"])
    except getopt.GetoptError:
        usage()
        sys.exit(2)

    for opt, arg in opts:
        if opt in ("-h", "--help"):
            usage()
            sys.exit()
        elif opt == "-f":
            ota_pkg = arg
        else:
            usage()
            sys.exit()
    try:
        pkg = ota_sign()
        pkg(ota_pkg)
    except (BaseException, Exception) as e:
        logging.error(e)


if __name__ == '__main__':
    main(sys.argv)
