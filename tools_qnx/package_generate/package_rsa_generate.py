# -*- coding: utf-8 -*-
# !/usr/bin/python3
''' Package RSA Generator

Usage:
    package_rsa_generate.py [<options>]
Options:
    -P <input private key (eg. ./testdata/openssl_oem3k_priv.pem/)>
    -S <input update.zip (eg. ./update.zip)>
    -O <output path(eg. ./output/)>
'''

import logging
import shutil
from shutil import which
import sys
import os
from getopt import getopt, GetoptError
from pprint import pprint

script_path = os.path.dirname(os.path.realpath(__file__))

options = {
    'debug': False,
    'private_key':'',
    'output_path':'',
    'original_file':'',
}
def process_command_line(argv):
    try:
        opts, args = getopt(argv, "hP:O:S:")
    except GetoptError:
        print('CLI option error')
        print(__doc__)
        sys.exit(1)

    global options
    for opt, arg in opts:
        if opt == '-h':
            print(__doc__)
            sys.exit(0)
        elif opt in ("-P"):
            options['private_key'] = arg
        elif opt in ("-O"):
            options['output_path'] = arg
        elif opt in ("-S"):
            options['original_file'] = arg

    if options['debug']:
        pprint(options)


class PackageRsaGenerate():
    def __init__(self,private_key, output_file, original_file):
        self.private_key_path= private_key
        self.output_path = output_file
        self.original_path = original_file

        self.sig_file_name = "update.sig"
        self.sig_header_name = "update.h"
        self.rsa_name = "update.rsa"

        self.sig_header_path = self.output_path + "/" + self.sig_header_name
        self.sig_file_path = self.output_path + "/" + self.sig_file_name
        self.rsa_file_path = self.output_path + "/" + self.rsa_name
        pass

    def path_check(self):
        if not os.path.exists(self.private_key_path):
            logging.error("private key not exist:" + self.private_key_path)
            return False

        if not os.path.exists(self.original_path):
            logging.error("original file not exist:" + self.original_path)
            return False

        if not os.path.exists(self.output_path):
            logging.debug("create output path:" + self.output_path)
            os.makedirs(self.output_path)

        if os.path.exists(self.sig_file_path):
            logging.warning("already exist and delete it:" + self.sig_file_path)
            os.remove(self.sig_file_path)

        if os.path.exists(self.sig_header_path):
            logging.warning("already exist and delete it:" + self.sig_header_path)
            os.remove(self.sig_header_path)

        return True

    def generate_sig_file(self):
        try:
            if which('openssl') is None:
                print(r'''
                ***************************************
                    please install openssl
                ***************************************
                ''')
                return False

            openssl_cmd = "openssl dgst -sha256 -sigopt rsa_padding_mode:pss -sigopt rsa_pss_saltlen:-1 -sign " + self.private_key_path + " -out " + self.sig_file_path + " " + self.original_path
            logging.info("Run cmd: " + openssl_cmd)
            if os.system(openssl_cmd) != 0:
                logging.error("Run cmd failed: " + openssl_cmd)
                return False

            if which('xxd') is None:
                print(r'''
                ***************************************
                    please install xxd
                ***************************************
                ''')

            xxd_cmd = "xxd -i " + self.sig_file_path + " > " + self.sig_header_path
            logging.info("Run cmd: " + xxd_cmd)

            if os.system(xxd_cmd) != 0:
                logging.error("Run cmd failed: " + xxd_cmd)
                return False

            rsa_content = []

            if os.path.exists(self.sig_header_path):
                with open(self.sig_header_path,'r') as f:
                    first_line = f.readline()
                    line = f.readline()
                    while line:
                        if "}" in line:
                            break
                        rsa_content.append(line.strip().replace("\n",""))
                        line = f.readline()



            with open(self.rsa_file_path,"w") as f:
                str = ' '
                f.write(str.join(rsa_content))


            return True
        except:
            logging.error("check path exist error")
            logging.error("------------------------------------------")
            import traceback
            traceback.print_exc()
            logging.error("------------------------------------------")
            return False


def main():
    process_command_line(sys.argv[1:])
    LOG_FORMAT = "%(levelname)s - :%(message)s"
    logging.basicConfig(level=logging.DEBUG, format=LOG_FORMAT)
    global options

    packageRsaGenerate = PackageRsaGenerate(options["private_key"], options["output_path"], options["original_file"])

    if packageRsaGenerate.path_check():
        logging.info("path check success!")
        if packageRsaGenerate.generate_sig_file():
            logging.info("Success generate file , please confirm the update.rsa!!")
            return
    logging.error("Failed generate file");

if __name__ == "__main__":
    main()


