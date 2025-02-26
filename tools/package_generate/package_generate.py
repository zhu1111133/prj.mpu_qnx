# -*- coding: utf-8 -*-
# !/usr/bin/python3
''' Package Generator

Usage:
    package_generate.py [<options>]
Options:
    -c <input configure path(eg.  ./manifest/package_generate_config.json)>
    -A <input Master SOC path(eg. ./chipcode/j6e_sdk/out/release-gcc_11.4-64/target/product/img_packages)>
    -E <input Ethernet path(eg. ./)>
    -V <input Version path(eg. ./)>
    -O <output path(eg. ./output/)>
    -K <Auth key path(./id_rsa)>
    -b <generate backup package>
'''
import collections
import glob

import json
import logging
import os
import sys
import zipfile
import shutil
from pprint import pprint
from getopt import getopt, GetoptError
from tempfile import TemporaryDirectory

from horizon_pkg_generate import HRPackageGenerate
from bsw_pkg_generate import BSWPackageGenerate
###############################################################################
# setup
if hasattr(sys, '_MEIPASS'):
    script_path = sys._MEIPASS
else:
    script_path = os.path.dirname(os.path.realpath(sys.argv[0]))
# script_path = os.path.dirname(os.path.realpath(__file__))

options = {
    'debug': False,
    'package_generate_config': os.path.join(script_path, 'manifest/package_generate_config.json'),
    'MSOC_path': "",
    'ETH_path': "",
    'VER_path': "",
    'Output_path': "",
    'type': "zip",
    'Auth_path': "",
    "backup_pkg": False

}

config = {}

ToolVersion = "1.0.9"

###############################################################################
# process command line options


def process_command_line(argv):
    try:
        opts, args = getopt(argv, "hbc:A:E:O:V:K:")
    except GetoptError:
        print('CLI option error')
        print(__doc__)
        sys.exit(1)

    global options
    for opt, arg in opts:
        if opt == '-h':
            print(" Version:" + ToolVersion)
            print(__doc__)
            sys.exit(0)
        elif opt in ("-b"):
            options['backup_pkg'] = True
        elif opt in ("-c"):
            options['package_generate_config'] = arg
        elif opt in ("-A"):
            options['MSOC_path'] = arg
        elif opt in ("-E"):
            options['ETH_path'] = arg
        elif opt in ("-V"):
            options['VER_path'] = arg
        elif opt in ("-O"):
            options['Output_path'] = arg
        elif opt in ("-K"):
            options['Auth_path'] = arg

    if options['debug']:
        pprint(options)


class PackageName():
    SOCM = 'MasterSoc'
    ETH = 'Ethernet'


class ETHPackageGenerate():
    def __init__(self, dest_path):
        self.modules = collections.OrderedDict()
        self.module_size = 0
        self.dest_path = dest_path
        pass

    def parse_version_file(self, filename):
        # read file
        try:
            file = open(filename, 'r')
            lines = file.readlines()
            file.close()
            # go through the muc info
            header_items = None

            for line in lines:
                if not line.startswith('|'):
                    continue;

                if header_items == None:
                    items = [x.strip().lower() for x in line.strip('\n|').split('|')]
                    header_items = items
                    continue;

                items = [x.strip() for x in line.strip('\n|').split('|')]
                module = collections.OrderedDict()
                for index in range(len(items)):
                    if items[index].strip() != "NA":
                        module[header_items[index]] = items[index]
                if 'module_type' not in module:
                    module["module_type"] = "module"
                if 'comments' in module:
                    del module['comments']
                self.modules[self.module_size] = module
                self.module_size += 1

        except:
            import traceback
            traceback.print_exc()
            return False

        return True

    def generate_eth_package(self, package_path):
        logging.debug("generate_eth_package")
        eth_install_set = {
            "packages": []
        }

        if not os.path.exists(self.dest_path):
            os.mkdir(self.dest_path)
        for module in self.modules.values():
            m = {}
            for key, value in module.items():
                m[key] = value
                if key == 'ignore' and value == '1':
                    break
            else:  # if not break
                eth_install_set["packages"].append(m)
                logging.info(m)
                src_hex = package_path + '/' + m['filename']
                if os.path.exists(src_hex):
                    shutil.copy(src_hex, self.dest_path + '/' + m['filename'])
                else:
                    logging.error("HEX not exist!!" + src_hex)
                    return False

        out_file = open(self.dest_path + "/manifest.json", "w")
        json.dump(eth_install_set, out_file, indent=6)
        out_file.close()
        return True


class PackageGenerate():
    def __init__(self):
        '''
        input_path_list format:
        input_path_list has following format:
        [
        {
            "name": "MasterSoc",
            "path": "",
            "ucm": "UCM1",
            "package_name": "app_1",
            "nv_authkey" : ""
        },
        ...
        ]
        '''
        self.input_path_list = []
        self.output_path = {}
        self.temporary_path = ""
        self.module_size = 0
        self.sw_variant_map = {}

    def input_path_list(self):
        return self.input_path_list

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

    def update_path_from_args(self):

        global config
        global options
        for package in config['input_config']['package_info']:
            if package['name'] == 'MasterSoc' and len(options['MSOC_path']) > 0:
                package['path'] = options['MSOC_path']
                logging.info("update config by args MasterSoc path" + options['MSOC_path'] + " key:" + options['Auth_path'])
            if package['name'] == 'MasterSoc':
                if 'nv_authkey' in package and len(options['Auth_path']) > 0:
                    package['nv_authkey'] = options['Auth_path']

            if package['name'] == 'Ethernet' and len(options['ETH_path']) > 0:
                package['path'] = options['ETH_path']
                logging.info("update config by args Ethernet path" + options['ETH_path'])

        self.input_path_list = config['input_config']['package_info']

        if len(options['Output_path']) > 0:
            config['output_config'] = options['Output_path']
            self.output_path['path'] = config['output_config']
            logging.info("update config by args Output path" + options['Output_path'])

        if len(self.temporary_path) == 0:
            self.temporary_path = self.output_path['path'] + "/temp/"
            config['temporaryDirectory'] = self.temporary_path
            logging.info("due to temp path is empty, create temp path to:" + self.temporary_path)

        if len(options['VER_path']) > 0:
            sw_path = options['VER_path']

            if os.path.exists(sw_path):
                with open(sw_path,"r") as f:
                    lines = f.readlines()
                    for line in lines:
                        line_list = line.split("=")
                        if len(line_list) > 1:
                            if "variant" in line_list[0].lower():
                                self.sw_variant_map[line_list[0].lower()] = line_list[1].strip("\n")
                            if "build_id" in line_list[0].lower():
                                self.sw_variant_map[line_list[0].lower()] = line_list[1].strip("\n")
                            if "ecu_software_ver" in line_list[0].lower():
                                self.sw_variant_map[line_list[0].lower()] = line_list[1].strip("\n")
                pass

            pass

        logging.info(self.sw_variant_map)
        logging.info("update generate package type: " + options['type'])

    def loadJsonConfig(self, jsonpath, output):
        logging.info("loadJsonConfig")
        '''
        this function will check the config json format
        :param path:
        :return:
        '''
        global config
        global options
        try:
            with open(jsonpath) as f:
                config = json.load(f)
                # logging.debug(pprint(config))
        except:
            logging.error("open json file error:" + jsonpath)
            return False
        try:
            self.input_path_list = config['input_config']['package_info']
            self.output_path = config['output_config']
            self.temporary_path = config['temporaryDirectory']

        except:
            logging.error("manifest format error")
            import traceback
            traceback.print_exc()
            return False

        self.update_path_from_args()

        if not self.check_path_exist():
            return False
        with open(self.output_path['path'] + "/package_generate_config_only_for_check.json", 'w') as f:
            json.dump(config, f, indent=4, ensure_ascii=False)
        return True

    def generate_horizon_package(self, inputpath_list, outputpath_list):
        '''
        inputpath_list:
        [
            {"name": "MasterSoc", "path": "", "ucm": "UCM1", "package_name": "app_1","nv_authkey" : ""},
            ...
        ]
        outputpath_list:
        [
            {'name': 'MasterSoc', 'path': '/home/ige1szh/j6epkg/temp//MasterSoc'},
            {'name': 'Ethernet', 'path': '/home/ige1szh/j6epkg/temp//Ethernet'},
            ...
        ]
        '''
        logging.info("================step 1 generate horizon package Start =====================")

        try:
            for src_package in inputpath_list:
                outputpath_dict = {}
                outputpath_dict["name"] = src_package['name']
                outputpath_dict["path"] = self.temporary_path + '/' + src_package['name']

                if src_package['name'] in (PackageName.SOCM):
                    logging.info("====>generate horizon package for " + src_package['name'])

                    hr_generate = HRPackageGenerate()

                    if not hr_generate.generate_horizon_package(src_package['path'],outputpath_dict["path"], options['backup_pkg']):
                        logging.error("Generate" + src_package['name'] + " Error")
                        return False

                if src_package['name'] in (PackageName.ETH):
                    logging.info("====>generate " + src_package['name'])
                    eth_generate = ETHPackageGenerate(outputpath_dict["path"])
                    if not eth_generate.parse_version_file(src_package['path'] + '/' + src_package['template']):
                        logging.error("!!!parse version file failed " + src_package['path'] + '/' + src_package['template'])
                        return False
                    if not eth_generate.generate_eth_package(src_package['path']):
                        logging.error("!!!generate eth package failed")
                        return False
                    pass
                logging.info("outputpath_dict: ")
                logging.info(outputpath_dict)
                outputpath_list.append(outputpath_dict)

        except:
            import traceback
            traceback.print_exc()
            return False

        logging.info("================step 1 generate horizon package End =====================")
        return True

    def generate_vrte_package(self, inputpath_list, outputpath_list):
        '''
        inputpath_list:
        [
            {'name': 'MasterSoc', 'path': '/home/ige1szh/j6epkg/temp//MasterSoc'},
            {'name': 'Ethernet', 'path': '/home/ige1szh/j6epkg/temp//Ethernet'},
            ...
        ]
        outputpath_list:

        '''
        logging.info("================step 2 generate bsw package Start type:=====================")

        software_package_dict = {}
        for item in self.input_path_list:
            software_package_dict[item["name"]] = item["package_name"]
        ucm_name_dict = {}
        for item in self.input_path_list:
            ucm_name_dict[item["package_name"]] = item["ucm"]

        outputpath_dict = {}
        try:

            # crate app_x for SOC
            for src_package in inputpath_list:

                outputpath_dict["name"] = software_package_dict[src_package['name']]
                outputpath_dict["path"] = self.temporary_path + '/' + software_package_dict[src_package['name']]

                if src_package['name'] == PackageName.SOCM:
                    self.bswGenerate = BSWPackageGenerate(outputpath_dict["path"])

                    logging.info("================generate BSW package  =====================")
                    outputpath_list.append(self.bswGenerate.generate_software_package_bsw(src_package["path"], src_package['name']))

            # crate app_x for ETH
            ETHsOutput = ""
        
            self.bswGenerate = BSWPackageGenerate(outputpath_dict["path"])

            for src_package in inputpath_list:
                outputpath_dict["name"] = software_package_dict[src_package['name']]
                outputpath_dict["path"] = self.temporary_path + '/' + software_package_dict[src_package['name']]
                if src_package['name'] in (PackageName.ETH):
                    ETHsOutput = self.bswGenerate.create_eth_software_artefact(src_package["path"], 0, src_package['name'])

            if len(ETHsOutput) > 0:
                outputpath_list.append(ETHsOutput)

            logging.info("outputpath_list:")
            logging.info(outputpath_list)

            # create vehiclepkg
            self.bswGenerate = BSWPackageGenerate(self.temporary_path + "/vehiclepkg")
            self.bswGenerate.generate_vehicle_package(outputpath_list, ucm_name_dict)

        except:
            import traceback
            traceback.print_exc()
            return False
        logging.info("================step 2 generate bsw package End =====================")
        return True
    
    def generate_bsw_package(self, inputpath_list):
        return self.bswGenerate.generate_bsw_package(inputpath_list, self.sw_variant_map, self.temporary_path,self.output_path, "full", ToolVersion)
        pass

    def find_matching_file(self, directory, pattern):
        file_paths = glob.glob(os.path.join(directory, pattern))
        if len(file_paths) == 1:
            return os.path.basename(file_paths[0])
        else:
            logging.error("Error: Not match any file ")
            return None

    def process_file_names(self, directory, file_names):
        processed_names_path = []
        for file_name in file_names:
            matching_file = self.find_matching_file(directory + "/", file_name)

            if matching_file:
                processed_names_path.append(matching_file)
            else:
                processed_names_path.append(file_name)

        unique_processed_names_path = list(set(processed_names_path))
        unique_processed_names = [os.path.basename(file) for file in unique_processed_names_path]
        return unique_processed_names

def main():
    process_command_line(sys.argv[1:])
    LOG_FORMAT = "%(levelname)s - :%(message)s"
    logging.basicConfig(level=logging.DEBUG, format=LOG_FORMAT)

    pkgGenerate = PackageGenerate()

    nvgenerate_input = []
    if pkgGenerate.loadJsonConfig(options['package_generate_config'], nvgenerate_input):
        logging.info("manifest check ok ")

        package_input_list = pkgGenerate.input_path_list
        hrgenerate_output_list = []

        if not pkgGenerate.generate_horizon_package(package_input_list, hrgenerate_output_list):
            logging.error("Generate Horizon Package Failed")
            sys.exit(1)

        vrtegenerate_output_list = []


        if not pkgGenerate.generate_vrte_package(hrgenerate_output_list, vrtegenerate_output_list):
            logging.error("Generate VRTE package failed")
            sys.exit(1)

        if not pkgGenerate.generate_bsw_package(vrtegenerate_output_list):
            logging.error("Generate BSW package failed")
            sys.exit(1)


if __name__ == '__main__':
    main()
