# -*- coding: utf-8 -*-
# !/usr/bin/python3
''' Generate Firmware Image

Usage:
    generate_firmware_image.py [<options>]
Options:
    -A <input Master SOC path(eg. ./WAVE3.3_P-B0-standard-debug/642-63663-0001-001_TS2/flash-images/)>
    -B <input Slave SOC path(eg. ./WAVE3.3_S-B0-standard-debug/642-63663-0001-001_TS2/flash-images/)>
    -C <input Master MCU Path(eg. ./WAVE3-MCU-develop-202303220202CST-DPC_APL_SLAVE-DPC/)>
    -D <input Slave MCU Path path(eg. ./WAVE3-MCU-develop-202303220202CST-DPC_APL_SLAVE-DPC/)>
    -E <input Ethernet path(eg. ./)>
    -V <input Version path(eg. ./)>
    -O <output path(eg. ./output/)>
'''

import logging
import shutil
from shutil import which
import sys
import os
from getopt import getopt, GetoptError
from pprint import pprint
from nvdia_pkg_generate import NVPackageGenerate

script_path = os.path.dirname(os.path.realpath(__file__))


options = {
    'debug': False,
    'MSOC_path': "",
    'SSOC_path': "",
    'MMCU_path': "",
    'SMCU_path': "",
    'ETH_path': "",
    'Output_path': "",
}

class FirmwareGenerate():
    def __init__(self):
        self.version = 1
        self.input_path_list = []
        self.output_path = {}
        self.temporary_path = ""
        self.module_size = 0
        self.sw_variant_map = {}
    def check_path_exist(self):
        '''
        this function will check the path and create path
        :param path:
        :return:
        '''
        try:
            modify_input_path_list = self.input_path_list.copy()
            # check the input package path
            for device in self.input_path_list:
                if not os.path.exists(device['path']) and len(device['path']) > 0:
                    logging.error("input package path not exist: " + device['name'])
                    return False
                else:
                    if len(device['path']) == 0:
                        modify_input_path_list.remove(device)
                        logging.warning("input package path is empty: " + device['name'] + " do remove ")

            self.input_path_list = modify_input_path_list

            if os.path.exists(self.output_path['path']):
                logging.debug("delete path:" + self.output_path['path'])
                shutil.rmtree(self.output_path['path'])

            if os.path.exists(self.temporary_path):
                logging.debug("delete path:" + self.temporary_path)
                shutil.rmtree(self.temporary_path)

            logging.debug("create output path:" + self.output_path['path'])
            os.makedirs(self.output_path['path'])

            logging.debug("create temporary path:" + self.temporary_path)
            os.makedirs(self.temporary_path)
        except:
            logging.error("check path exist error")
            logging.error("------------------------------------------")
            import traceback
            traceback.print_exc()
            logging.error("------------------------------------------")
            return False

        return True

def process_command_line(argv):
    try:
        opts, args = getopt(argv, "hA:B:C:D:E:O:")
    except GetoptError:
        print('CLI option error')
        print(__doc__)
        sys.exit(1)

    global options
    for opt, arg in opts:
        if opt == '-h':
            print(__doc__)
            sys.exit(0)
        elif opt in ("-A"):
            options['MSOC_path'] = arg
        elif opt in ("-B"):
            options['SSOC_path'] = arg
        elif opt in ("-C"):
            options['MMCU_path'] = arg
        elif opt in ("-D"):
            options['SMCU_path'] = arg
        elif opt in ("-E"):
            options['ETH_path'] = arg
        elif opt in ("-O"):
            options['Output_path'] = arg

    if options['debug']:
        pprint(options)

def main():
    process_command_line(sys.argv[1:])
    LOG_FORMAT = "%(levelname)s - :%(message)s"
    logging.basicConfig(level=logging.DEBUG, format=LOG_FORMAT)
    global options

    firmwareGenerate = FirmwareGenerate()
    logging.error("Failed generate file")

if __name__ == '__main__':
    main()