#!/usr/bin/env python3

import os
import json
import sys
import getopt
import logging

import hashlib
from hb_sec import ota_pkg_sec
from parse_env import env_setup


class ota_sign():
    def __init__(self, ota_conf="${OTA_CONFIG_FILE}"):
        self.MAX_BUFFER = 128 * 1024 * 1024  # 128MB
        ota_conf = os.path.expandvars(ota_conf)
        if not os.path.isfile(ota_conf):
            logging.error(f"ota config file {ota_conf} not exits")
            sys.exit(-1)

        with open(ota_conf, "r") as f:
            conf = json.load(f)

        self.env = env_setup(conf["config"])
        self.otasg = ota_pkg_sec(self.env["sign_key"])

    def sign_pkg(self, pkg):
        # hash
        sha = hashlib.sha256()
        with open(pkg, 'rb') as f:
            while True:
                pkg_data = f.read(self.MAX_BUFFER)
                if not pkg_data:
                    break

                sha.update(pkg_data)

        signature = self.otasg.sign(sha.digest())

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
