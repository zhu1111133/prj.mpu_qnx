# -*- coding: utf-8 -*-
# !/usr/bin/python3

''' Delta Package Generator

Usage:
    delta_pkg_generate.py [<options>]
Options:
    -c <input configure path(eg.  ./manifest/delta_pkg_generate_config.json)>
    -A <input old version zip package path(eg. ./WAVE3-BSWSWUPDATE-develop-202305161003CST-B0_MCUDEMO-zip.zip)>
    -B <input new version zip package path(eg. ./WAVE3-BSWSWUPDATE-develop-202305171003CST-B0_MCUDEMO-zip.zip/)>
    -O <output path(eg. ./output/)>
    
'''
import re
import collections
import datetime
import hashlib
import json
import logging
import os
import sys
import zipfile
import shutil
from pprint import pprint
from getopt import getopt, GetoptError
from hashlib import sha256
from tempfile import TemporaryDirectory
from bsw_pkg_generate import BSWPackageGenerate
from horizon_pkg_generate import HRPackageGenerate


class PackageName():
    SOCM = 'MasterSoc'
    ETH = 'Ethernet'

###############################################################################
# setup
if hasattr(sys, '_MEIPASS'):
    script_path = sys._MEIPASS
else:
    script_path = os.path.dirname(os.path.realpath(sys.argv[0]))
# script_path = os.path.dirname(os.path.realpath(__file__))


options = {
    'debug': False,
    'delta_pkg_generate_config': os.path.join(script_path, 'manifest/delta_pkg_generate_config.json'),
    'OldPkg_path': "",
    'NewPkg_path': "",
    'Output_path': "",
}

config = {}
ToolVersion = "1.0.9"

def process_command_line(argv):
    try:
        opts, args = getopt(argv, "hc:A:B:O:")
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
        elif opt in ("-c"):
            options['delta_pkg_generate_config'] = arg
        elif opt in ("-A"):
            options['OldPkg_path'] = arg
        elif opt in ("-B"):
            options['NewPkg_path'] = arg
        elif opt in ("-O"):
            options['Output_path'] = arg

    if options['debug']:
        pprint(options)

class PackageName():
    SOCM = 'MasterSoc'
    ETH = 'Ethernet'
    
class DeltaPackageGenerate:
    def __init__(self):
        self.version = 1
        self.input_path_list = []
        self.output_path = {}
        self.temporary_path = ""
        self.module_size = 0
        self.compress_type = "zip"
        self.sw_variant_old_map = {}
        self.sw_variant_map = {}
        self.hr_PackageGenerate = HRPackageGenerate()
        pass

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
                    logging.error("input package path not exist: " + device['name'] + device['path'])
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
            if package['name'] == 'OldPackage' and len(options['OldPkg_path']) > 0:
                package['path'] = options['OldPkg_path']
                logging.info("update config by args OldPackage path" + options['OldPkg_path'])

            if package['name'] == 'NewPackage' and len(options['NewPkg_path']) > 0:
                package['path'] = options['NewPkg_path']
                logging.info("update config by args NewPackage path" + options['NewPkg_path'])


        self.input_path_list = config['input_config']['package_info']

        if len(options['Output_path']) > 0:
            config['output_config'] = options['Output_path']
            self.output_path['path'] = config['output_config']
            logging.info("update config by args Output path" + options['Output_path'])

        if len(self.temporary_path) == 0:
            self.temporary_path = self.output_path['path'] + "/temp/"
            config['temporaryDirectory'] = self.temporary_path
            logging.info("due to temp path is empty, create temp path to:" + self.temporary_path)


    def loadJsonConfig(self, jsonpath, output):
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
            pass

        except:
            logging.error("manifest format error")
            import traceback
            traceback.print_exc()
            return False

        self.update_path_from_args()

        if not self.check_path_exist():
            return False
        # with open(self.output_path['path'] + "/package_generate_config_only_for_check.json", 'w') as f:
        #     json.dump(config, f, indent=4, ensure_ascii=False)
        return True

    def unzip(self, zip_path, output_path, output_list):
        try:
            logging.debug("start unzip file" + zip_path)
            if os.path.exists(zip_path):
                zip_file = zipfile.ZipFile(zip_path)
                if os.path.isdir(output_path):
                    os.rmdir(output_path)
                os.mkdir(output_path)

                for names in zip_file.namelist():
                    output_list.append(output_path + "/" + names)
                    logging.debug("unzip to ==> " + output_path + "/" + names)
                    zip_file.extract(names, output_path)
                zip_file.close()

            return True
        except:
            logging.error("unzip error")
            import traceback
            traceback.print_exc()
            return False
        
    def unzip_nv_package(self, name, unzip_output_packages):
        logging.info(name + ": " + unzip_output_packages)
        pass

    def unzip_package(self,zip_packages, unzip_output_packages, key):
        try:

            if os.path.exists(zip_packages["path"]):
                output_path = self.temporary_path+ "/" + zip_packages["name"] + "/"

                output_list = []
                if not self.unzip(zip_packages["path"], output_path, output_list):
                    return False

                #   "app_1": {"old":"","new":""},
                #   "app_2": {"old":"","new":""},
                #   "app_3": {"old":"","new":""},

                for name in output_list:
                    name_key = os.path.basename(name)
                    dic = {key : output_path + "/" + name_key}
                    if name_key not in unzip_output_packages:
                        unzip_output_packages[name_key] = {}
                    unzip_output_packages[name_key].update(dic)

                return True
            else:
                logging.info("package is not exit" + zip_packages["path"])
                return False
        except:
            logging.error("unzip_package error")
            import traceback
            traceback.print_exc()
            return False

    def prepare_delta_app_package(self, package_app_path, tmp_path , name , outpput_list):
        try:
            logging.info("prepare_delta_app_package")

            old_app_path = package_app_path["old"]
            old_unzip_path_app_path= tmp_path + "/old/"
            new_app_path = package_app_path["new"]
            new_unzip_path_app_path= tmp_path + "/new/"

            delta_unzip_path_app_path = tmp_path + "/" + name + "/"

            old_app_list_path = []
            new_app_list_path = []
            delta_app_list_path = []
            relative_app_list_path = []

            if not os.path.exists(old_unzip_path_app_path):
                logging.info("Create old path: " + old_unzip_path_app_path)
                os.makedirs(old_unzip_path_app_path)

            if not os.path.exists(new_unzip_path_app_path):
                logging.info("Create new path: " + new_unzip_path_app_path)
                os.makedirs(new_unzip_path_app_path)

            if not os.path.exists(delta_unzip_path_app_path):
                logging.info("Create target path: " + delta_unzip_path_app_path)
                os.makedirs(delta_unzip_path_app_path)

            if os.path.exists(old_app_path):
                self.unzip(old_app_path, old_unzip_path_app_path, old_app_list_path)
            else:
                logging.error("File not exist " + old_app_path)
                return False

            if os.path.exists(new_app_path):
                self.unzip(new_app_path, new_unzip_path_app_path, new_app_list_path)
            else:
                logging.error("File not exist " + new_app_path)
                return False
            
            if os.path.exists(new_app_path):
                self.unzip(new_app_path, delta_unzip_path_app_path, delta_app_list_path)
            else:
                logging.error("File not exist " + new_app_path)
                return False    

            logging.info("---- sort list -----")

            old_app_list_path.sort()
            new_app_list_path.sort()
            delta_app_list_path.sort()

            if len(new_app_list_path) != len(delta_app_list_path):
                logging.error("size not match:" + str(len(new_app_list_path) + " != " +  str(len(delta_app_list_path))))

            
            # match check
            for i in range(len(delta_app_list_path)):

                logging.debug(os.path.basename(delta_app_list_path[i]) + " <-->  " + os.path.basename(new_app_list_path[i]))
                if os.path.basename(delta_app_list_path[i]) != os.path.basename(new_app_list_path[i]):
                    logging.error("not match file list")
                    return False

            should_be_resort= False    


            if len(old_app_list_path) != len(delta_app_list_path):
                logging.error("old file num not match:" + str(len(old_app_list_path)) + " != " +  str(len(delta_app_list_path)))

            
            # match check
            for i in range(len(old_app_list_path), len(new_app_list_path)):
                old_app_list_path.append("")

            for i in range(len(new_app_list_path)):
                if len(old_app_list_path[i]) != 0:
                    if os.path.basename(new_app_list_path[i]) != os.path.basename(old_app_list_path[i]) :
                        should_be_resort= True
                        break
                else:
                    should_be_resort= True
                    break

            if should_be_resort:
                # no break
                logging.error("should resort old package list")
                
                temp_old_app_list_path = old_app_list_path.copy()
                # update the old applist
                for k in range(len(new_app_list_path)):
                    new_file_name = os.path.basename(new_app_list_path[k])

                    for j in range(len(temp_old_app_list_path)):
                        old_file_name = os.path.basename(temp_old_app_list_path[j])
                        if new_file_name == old_file_name:
                            logging.debug("find same name in old list:" + old_file_name)
                            old_app_list_path[k] = temp_old_app_list_path[j]

            for item in new_app_list_path:
                relative_path = "." + item.replace(new_unzip_path_app_path + "/artefact_0", "")
                relative_app_list_path.append(relative_path)
                logging.debug(relative_path)

      

            outpput_list.append(old_app_list_path)
            outpput_list.append(new_app_list_path)
            outpput_list.append(delta_app_list_path)
            outpput_list.append(relative_app_list_path)

            return True
        except:
            logging.error("create_delta_app_package error")
            import traceback
            traceback.print_exc()
            return False
        pass


    def filter_read_only_partition(self, root_path, prepare_all_output_list, output_delta_list, input_partition_list):
        """
            prepare_all_output_list[0]: old image list
            prepare_all_output_list[1]: new image list
            prepare_all_output_list[2]: delta image list (same with new image)
            prepare_all_output_list[3]: delta image relative path list (same with new image)
            prepare_all_output_list[4]: delta image relative path list (a new name with "_delta" )

            output_delta_list only include delta files

            output_delta_list[0]: old image list
            output_delta_list[1]: new image list
            output_delta_list[2]: delta image list (a new name with "_delta" )
            output_delta_list[3]: sha256hash code
            output_delta_list[4]: file size
            output_delta_list[5]: delta file size (if size is zero,should be remove)
        """
        try:

            partition_list = []
            if input_partition_list == None:
                for item in prepare_all_output_list[2]: # target include this json
                    if os.path.basename(item) == "ready_only_parition.json":
                        with open(item) as f:
                            partition_json = json.load(f)
                            logging.debug(partition_json)
                            partition_list = partition_json["read_only_parition"]
            else:
                logging.info("not use the ready_only_parition.json for filter read_only_parition")
                partition_list = input_partition_list

            old_image_list_for_delta=[]
            new_image_list_for_delta=[]
            target_image_list_for_delta=[]

            old_package_list = prepare_all_output_list[0]
            new_package_list = prepare_all_output_list[1]
            target_package_list = prepare_all_output_list[2]
            relative_app_path_list = prepare_all_output_list[3]
            relative_delta_app_path_list = []

            for index in range(len(new_package_list)):

                relative_delta_app_path = relative_app_path_list[index]

                new_image_path= new_package_list[index]

                image_name = os.path.basename(new_image_path)

                if image_name in partition_list:
                    logging.debug("start find which image is delta image (only read only will be generate)")
                    read_only_image_name = image_name

                    # start check if there is a old image that name in the json can be used for generating delta image

                    old_image_path = old_package_list[index]
                    old_image_name = os.path.basename(old_image_path)

                    if read_only_image_name == old_image_name:
                        logging.info("this image exist in the old package, so it is ok for generate delta image: " + read_only_image_name)
                        old_image_list_for_delta.append(old_image_path)
                        new_image_list_for_delta.append(new_image_path)
                    else:
                        logging.debug("this image not exist in the old package " + old_image_name + " " + read_only_image_name)

                    target_image_path = target_package_list[index]
                    target_image_name = os.path.basename(target_image_path)

                    if target_image_name == read_only_image_name:

                        new_delta_image_name=  os.path.splitext(target_image_name)[0]+ "_delta" + os.path.splitext(target_image_name)[1]
                        new_delta_image_name_path = os.path.normpath(os.path.dirname(target_image_path)) + "/"+ new_delta_image_name
                        logging.info("this image exist in the target package: " + new_delta_image_name_path)
                        target_image_list_for_delta.append(new_delta_image_name_path)

                        # replace the old name to delta name
                        target_package_list[index] = target_package_list[index].replace(target_image_name, new_delta_image_name )

                        if os.path.exists(target_image_path):
                            logging.info("Delete the image: " + target_image_path + " , it will be generated a new delta image")
                            os.remove(target_image_path)

                        # update the delta image relative for update the list of files.json
                        relative_delta_app_path = relative_delta_app_path.replace(target_image_name, new_delta_image_name)

                relative_delta_app_path_list.append(relative_delta_app_path)

            # update the delta image relative for update the list of files.json
            prepare_all_output_list.append(relative_delta_app_path_list)

            output_delta_list.append(old_image_list_for_delta)
            output_delta_list.append(new_image_list_for_delta)
            output_delta_list.append(target_image_list_for_delta)

            for index in range(len(output_delta_list[2])):
                # logging.debug(delta_list[0])
                logging.debug(output_delta_list[2][index] )

            return True
        except:
            logging.error("filter_read_only_partition error")
            import traceback
            traceback.print_exc()
            return False


    def nvdiff_generate(self, output_delta_list):
        try:
            tool_path = script_path + "/nvdiff/nvdiff"
            if not os.path.exists(tool_path):
                logging.error("not exist this tool : "+ tool_path)
                return False

            logging.debug(output_delta_list)

            for index in range(len(output_delta_list[2])):
                old_image_path = output_delta_list[0][index]
                new_image_path = output_delta_list[1][index]
                delta_image_path = output_delta_list[2][index]

                generate_cmd = tool_path + " " + old_image_path + " " + new_image_path + " " + delta_image_path

                logging.debug("start generate delta image:" + delta_image_path)
                logging.debug("delta cmd: " + generate_cmd)
                if os.system(generate_cmd) != 0:
                    logging.error("run cmd failed " + generate_cmd)
                    return False

            logging.debug("generate delta image finish")
            return True

        except:
            logging.error("nvdiff_generate")
            import traceback
            traceback.print_exc()
            return False

    def hash_sha256_generate(self, output_delta_list):
        try:
            logging.info("start generate hash code for delta image")
            file_hash_list = []
            file_size_list = []
            delta_file_size_list = []

            for file in output_delta_list[1]: # the new version file hash
                file_size_list.append(os.path.getsize(file))

                with open(file,"rb") as f:
                    bytes = f.read() # read entire file as bytes
                    readable_hash = hashlib.sha256(bytes).hexdigest();
                    file_hash_list.append(readable_hash)
                    logging.info("generate hash code => "  + file + " :" +readable_hash)

            output_delta_list.append(file_hash_list)
            output_delta_list.append(file_size_list)

            for delta_file in output_delta_list[2]:
                delta_file_size_list.append(os.path.getsize(delta_file))
                
            output_delta_list.append(delta_file_size_list)

            
            return True
        except:
           logging.error("hash_sha256_generate error")
           import traceback
           traceback.print_exc()
           return False



    def update_metadata_json(self, prepare_all_output_list, output_delta_list):
        """
            prepare_all_output_list[0]: old image list
            prepare_all_output_list[1]: new image list
            prepare_all_output_list[2]: delta image list (same with new image)
            prepare_all_output_list[3]: delta image relative path list (same with new image)
            prepare_all_output_list[4]: delta image relative path list (a new name with "_delta" )

            output_delta_list only include delta files

            output_delta_list[0]: old image list
            output_delta_list[1]: new image list
            output_delta_list[2]: delta image list (a new name with "_delta" )
            output_delta_list[3]: sha256hash code
            output_delta_list[4]: file size
            output_delta_list[5]: delta file size (if size is zero,should be remove)
        """
        try:

            logging.info("start update_metadata_json")
            new_image_path_list = prepare_all_output_list[1]
            delta_image_path_list = prepare_all_output_list[2]
            new_image_path_list_only_delta = output_delta_list[1]
            delta_image_path_list_only_delta = output_delta_list[2]
            hash_code_list_only_delta = output_delta_list[3]
            file_size_list_only_delta = output_delta_list[4]

            delta_image_old_relative_path_list = prepare_all_output_list[3]
            delta_image_new_relative_path_list = prepare_all_output_list[4]

            new_image_name_list_only_delta = [os.path.basename(path) for path in new_image_path_list_only_delta]
            delat_image_name_list_only_delta = [os.path.basename(path) for path in delta_image_path_list_only_delta]

            for index in range(len(delta_image_path_list)):
                file = delta_image_path_list[index]
                if os.path.basename(file) == "metadata.json":
                    logging.info("find update_metadata_json: " + file)
                    new_metadata_json = {}
                    with open(file) as f:
                        metadata_json = json.load(f)

                        logging.debug(json.dumps(metadata_json, indent=4, ensure_ascii=False))

                        new_metadata_json = metadata_json.copy()
                        procedure = metadata_json["procedure"]
                        new_procedure = []

                        for item in procedure:
                            new_item = item.copy()
                            new_procedure.append(item)

                            if "cmd" in item:
                                if item["cmd"] == "install_lock":
                                    disable_item = {
                                        "cmd":"disable_secure_data_validation_enforcement"
                                    }
                                    if disable_item not in procedure:
                                        new_procedure.append(disable_item)

                                if "img_fname" in item:
                                    image_name_list = item["img_fname"].split("$")
                                    image_name = image_name_list[-1]


                                    for num in range(len(new_image_name_list_only_delta)):
                                        if image_name == new_image_name_list_only_delta[num]:
                                            if "img_fname" in new_item and "img_type" in new_item:
                                                new_item["img_fname"] = item["img_fname"].replace(new_image_name_list_only_delta[num], delat_image_name_list_only_delta[num]) # use the delta name
                                                new_item["img_type"] = "delta"
                                            else:
                                                logging.error("not exist key img_fname or img_type")
                                                return False

                                            if "cmd" in new_item and "partition_name" in new_item:
                                                validate_item = {
                                                    "cmd": new_item["cmd"].replace("install","validate"),
                                                    "partition_name": new_item["partition_name"],
                                                    "data_size": str(file_size_list_only_delta[num]),
                                                    "hash_algorithm": "sha256",
                                                    "hash": hash_code_list_only_delta[num]
                                                }
                                                new_procedure.pop()
                                                new_procedure.append(new_item)
                                                # new_procedure.append(validate_item)
                                                continue
                                            else:
                                                logging.error("not exist key cmd or partition_name")
                                                return False
                                
                        new_metadata_json["procedure"] = new_procedure
                
                        
                        with open(file, 'w') as f:
                            logging.debug("update file:" + file)
                            json.dump(new_metadata_json, f, indent=4, ensure_ascii=False)

                        logging.debug(json.dumps(new_metadata_json, indent=4, ensure_ascii=False))

                       
                else: # not metadata
                    pass
            return True

        except:
            logging.error("update_metadata_json error")
            import traceback
            traceback.print_exc()
            return False

    def update_list_of_files_json(self, prepare_all_output_list):
        """
            prepare_output_list[2]: delta image list (same with new image)
 
        """
        try:
            logging.info("start update_list_of_files_json")

            delta_image_path_list = prepare_all_output_list[2]
            target_image_list = []
            delta_image_root_path = ""
            for file in delta_image_path_list:
                if os.path.basename(file) == "list_of_files.json":
                    delta_image_root_path = os.path.dirname(file)
                    logging.info("delta path:" + delta_image_root_path)
                    target_image_list = self.generate_list_of_files(delta_image_root_path)
                if "artefact_0" not in file:
                    target_image_list.append(file)

            prepare_all_output_list[2] = target_image_list

            return True

        except:
            logging.error("update_list_of_files_json error")
            import traceback
            traceback.print_exc()
            return False
        
    def generate_list_of_files(self, out_path):
        
        listfullpath = []
        listoffiles = []
        keywords = ["name", "type"]

        logging.info("generate list_of_files.json for " + out_path)

        # Walk through the output folder to list out all the files and folder
        with open(os.path.join(out_path, "list_of_files.json"), "w+") as out_file:
            for root, subdirs, files in os.walk(out_path):
                if 'rcm' in root:
                    continue
                delta_root=root
                root = root.replace(out_path, "./").replace("//", "/")
                
                listoffiles.append(dict(zip(keywords, [root, "dir"])))
                for filename in files:
                    listfullpath.append(os.path.join(delta_root, filename))
                    
                    file_path = os.path.join(root, filename)
                    listoffiles.append(dict(zip(keywords, [file_path, "file"])))

            out_file.write(json.dumps(listoffiles, indent=4, separators = (',',':')))
        
        return listfullpath

    def generate_nv_delta_package(self, root_path, delta_package_path_list, target_zip_path):

        try:
            logging.info("================generate_nv_delta_package Start ===================== : " + target_zip_path)
            with zipfile.ZipFile(target_zip_path, 'w') as zipfilep:
                for file in delta_package_path_list:
                    logging.debug("add file " + file + " ==> " + target_zip_path)
                    zipfilep.write(file, os.path.relpath(file, root_path), zipfile.ZIP_DEFLATED)

        except:
            logging.error("------------------------------------------")
            import traceback
            traceback.print_exc()
            logging.error("------------------------------------------")
            return False

        return True
    
    def generate_delta_package(self, root_path, delta_package_path_list, target_zip_path):

        try:
            logging.info("================generate_delta_package Start ===================== : " + target_zip_path)
            with zipfile.ZipFile(target_zip_path, 'w') as zipfilep:
                for file in delta_package_path_list:
                    logging.debug("add file " + file + " ==> " + target_zip_path)
                    zipfilep.write(file, os.path.relpath(file, root_path), zipfile.ZIP_DEFLATED)

        except:
            logging.error("------------------------------------------")
            import traceback
            traceback.print_exc()
            logging.error("------------------------------------------")
            return False

        return True

    def verify_meta_data_json(self, prepare_all_output_list, new_prepare_all_output_list):
        try:
            logging.debug("==> verify the package")
            delta_file_list = prepare_all_output_list[2].copy()

            for index in range(len(delta_file_list)):
                file_path = delta_file_list[index]
                if not os.path.exists(file_path):
                    logging.error("file not exist..  " + file_path)
                    return False

            logging.debug("1. check file size:")
            
            zero_size_file_list = []
            
            for index in range(len(delta_file_list)):
                file_path = delta_file_list[index]
                if os.path.getsize(file_path) == 0:
                    logging.error("file size is 0 :" + file_path)
                    zero_size_file_list.append(file_path)

            
            for index in range(len(delta_file_list)):
                if delta_file_list[index] not in zero_size_file_list:
                    for j in range(len(prepare_all_output_list)):
                        if len(new_prepare_all_output_list) <= j:
                            new_prepare_all_output_list.append([])

                        logging.info("size: --> " + str(len(new_prepare_all_output_list)) + " j=" + str(j)  + " index=" + str(index))
                        new_prepare_all_output_list[j].append(prepare_all_output_list[j][index])
            
            logging.debug("copy list")

            logging.debug("2. remove 0 size file ")

            meta_data_json_path = ""
            list_of_files_json_path = ""

            for item in delta_file_list:
                file_name= os.path.basename(item)
                if file_name == "metadata.json":
                    meta_data_json_path = item
                if file_name == "list_of_files.json":
                    list_of_files_json_path = item
            
            meta_data_json_data = {}
            list_of_files_json_data = {}

            new_meta_data_json_data = {}
            new_list_of_files_json_data = {}


            if os.path.exists(meta_data_json_path):
                with open(meta_data_json_path, "r") as f:
                    logging.debug("load meta data json:" + meta_data_json_path)
                    meta_data_json_data = json.load(f)
                    new_meta_data_json_data = meta_data_json_data.copy()
                
            if os.path.exists(list_of_files_json_path):
                with open(list_of_files_json_path, "r") as f:
                    logging.debug("load list file json:" + list_of_files_json_path)
                    list_of_files_json_data = json.load(f)
                    new_list_of_files_json_data = list_of_files_json_data.copy()

            for zero_file in zero_size_file_list:

                zero_file_name = os.path.basename(zero_file)

                logging.info("delete file:" + zero_file)
                os.remove(zero_file)

                

                if "procedure" not in meta_data_json_data:
                    logging.error("not exists")
                    logging.debug(meta_data_json_data)
                    return False

                logging.info("start update meta_data_json_data")
                for item in meta_data_json_data["procedure"]:
                    if "img_fname" in item:
                        # search zero file in meta data json
                        logging.debug(item["img_fname"])
                        if item["img_fname"].find(zero_file_name) > 0:
                            new_meta_data_json_data["procedure"].remove(item)
                            logging.info("remove item from: new_meta_data_json_data")

                            partition_name = item["partition_name"]
                            cmd = item["cmd"]
                       
                            for delete_item in meta_data_json_data["procedure"]:
                                logging.debug(delete_item)

                                if "partition_name" in delete_item and "cmd" in delete_item:
                                    if delete_item["partition_name"] == item["partition_name"] and delete_item["cmd"] == item["cmd"] :
                                        new_meta_data_json_data["procedure"].remove(delete_item)
                                        break
                
                with open(meta_data_json_path, 'w') as f:
                    logging.debug("update file:" + meta_data_json_path)
                    json.dump(new_meta_data_json_data, f, indent=4, ensure_ascii=False)

                logging.info("start update list_of_files_json_data")

                for item in list_of_files_json_data:
                    if "name" in item:
                        # search zero file in meta data json
                        if item["name"].find(zero_file_name) > 0:
                            new_list_of_files_json_data.remove(item)
                            logging.info("remove item from: new_list_of_files_json_data")
                    
                with open(list_of_files_json_path, 'w') as f:
                    logging.debug("update file:" + list_of_files_json_path)
                    json.dump(new_list_of_files_json_data, f, indent=4, ensure_ascii=False)
        except:
            logging.error("verify_meta_data_json error")
            import traceback
            traceback.print_exc()
            return False
        return True
    
    def update_auth_json(self, new_prepare_all_output_list,num):
        
        logging.info("update_auth_json :" + str(num))
        if hasattr(sys, '_MEIPASS'):
            script_path = sys._MEIPASS
        else:
            script_path = os.path.dirname(os.path.realpath(sys.argv[0]))

        signer = script_path + "/dupkg/dupkg/builtin/auth/signer"
        private_path = script_path + "/manifest/delta_auth"
        auth_json_path = script_path + "/dupkg/dupkg/template/dupkg_3.2_wave3_template/master_meta/AuthPkg/auth.json"

        input_output_path = ""

        for item in new_prepare_all_output_list[2]:
            if os.path.exists(item):
                if os.path.basename(item) == "auth_conf.json" or os.path.basename(item) == "auth_conf.json.sig":
                    input_output_path = os.path.dirname(item) + "/"
                    os.remove(item)
                    logging.info("delete " + item)

        logging.info("remove all the bhash file:" + input_output_path)
        for root, dirs, files in os.walk(input_output_path, topdown=False):
            for name in files:
                if re.match(".*\.bhash$", name):
                    os.remove(os.path.join(root, name))
                    logging.info("delete " + os.path.join(root, name))

        
        signer_cmd = signer + " --config " + auth_json_path + " --auth_config_private_key_file " + private_path + " --base_os 5.2.9 --tegrasign unknown" + " --in " + input_output_path + "/" + " --out " + input_output_path
        logging.debug(signer_cmd)
        if os.system(signer_cmd) != 0:
            return False
        return True

    def generate_new_package(self, input_array_list, output_list):
        """
            input_array_list = {
                  "app_1": {"old":"","new":""},
                  "app_2": {"old":"","new":""},
                  "app_3": {"old":"","new":""},
            }
        """
        try:
            logging.info("-------------step2 start generate packages-------------")
            target_path = self.temporary_path+ "/delta/"
            if not os.path.exists(target_path):
                logging.info("Create target path:" + target_path)
                os.mkdir(target_path)

            logging.info(input_array_list)
            for key in sorted(input_array_list):
                logging.info(key)
                if key in ["app_1", "app_2"]:
                    """
                        prepare_output_list[0]: old image list (full path)
                        prepare_output_list[1]: new image list  (full path)
                    """
                    prepare_output_list = []
                    temp_path = self.temporary_path + "/" + key + "/"
                    if not self.prepare_delta_app_package(input_array_list[key], temp_path , key , prepare_output_list):
                        logging.error("prepare delta package failed")
                        return False
                    """
                        only include read only image path:
                        
                         output_delta_list[0]: old image list (full path)
                         output_delta_list[1]: new image list (full path)
                     """
                
                    """
                    ├── app_1
                    │   ├── artefact_0
                    │   │   ├── all_in_one_full_signed.signature
                    │   │   ├── all_in_one_full_signed.zip
                    │   │   ├── j6e-gpt-midtrim.json
                    │   │   └── manifest.json
                    │   └── manifest.json
                    ├── new
                    │   ├── artefact_0
                    │   │   ├── all_in_one_full_signed.signature
                    │   │   ├── all_in_one_full_signed.zip
                    │   │   ├── j6e-gpt-midtrim.json
                    │   │   └── manifest.json
                    │   └── manifest.json
                    └── old
                        ├── artefact_0
                        │   ├── all_in_one_full_signed.signature
                        │   ├── all_in_one_full_signed.zip
                        │   ├── j6e-gpt-midtrim.json
                        │   └── manifest.json
                        └── manifest.json
                    """
                    # input path
                    current_app_path =  temp_path+ "/"+ key

                    delta_package_file_path = current_app_path + "/artefact_0/all_in_one_full_signed.zip"
                    delta_package_signature_file_path = current_app_path + "/artefact_0/all_in_one_full_signed.signature"

                    gpt_json_file_path = current_app_path + "/artefact_0/j6e-gpt-midtrim.json"
                    old_package_file_path = self.temporary_path + "/" + key + "/old/artefact_0/all_in_one_full_signed.zip"
                    new_package_file_path = self.temporary_path + "/" + key + "/new/artefact_0/all_in_one_full_signed.zip"

                    # output path
                    target_zip_path = target_path + "/"  + key + "/" + key
                    new_delta_package_path = current_app_path + "/artefact_0/"
                    new_delta_package_manifest_path = new_delta_package_path  + "manifest.json"

                    # temp path
                    prepare_dir_path = current_app_path + "/deploy/"
                    deploy_path = prepare_dir_path + "/all_in_one_full_signed_new/"

                    # unzip the new full package 
                    if not self.hr_PackageGenerate.unpack_horizon_package(new_package_file_path, deploy_path):
                        logging.error("unpack_horizon_package failed")
                        return False

                    # delete the full package in the delta dir
                    os.remove(delta_package_file_path)
                    os.remove(delta_package_signature_file_path)
                    
                    # generate inc package and update manifest
                    if not self.hr_PackageGenerate.generate_horizon_inc_package(deploy_path, prepare_dir_path, gpt_json_file_path, old_package_file_path, new_delta_package_path):
                        logging.error("generate_horizon_package failed")
                        return False

                    appGenerate = BSWPackageGenerate(current_app_path)
                    # get new package's max image size
                    max_new_img_size = appGenerate.calculate_max_file_size(deploy_path)
                    shutil.rmtree(prepare_dir_path)

                    appGenerate.generate_software_package_bsw(new_delta_package_path, PackageName.SOCM, True, max_new_img_size)
                    
                    shutil.copy(current_app_path + "/" + key, target_path)

                    continue
                
                if key == "vehiclepkg":
                    # create vehiclepkg
                    bswGenerate = BSWPackageGenerate(self.temporary_path + "/vehiclepkg")

                    for root, dirs, files in os.walk(target_path):
                        for file in files:
                            output_list.append(os.path.join(root, file))


                    # TODO read the name dict from the json
                    ucm_name_dict = {}
                    ucm_name_dict["app_1"] = "UCM1"
                    ucm_name_dict["app_2"] = "UCM2"
                    ucm_name_dict["app_3"] = "UCM3"
                    bswGenerate.generate_vehicle_package(output_list, ucm_name_dict)

                    # shutil.copy(self.temporary_path + "/vehiclepkg/vehiclepkg", target_path)

                    continue  

                if key == "manifest.json":
                    if "new" in input_array_list[key]:
                        with open(input_array_list[key]["new"], "r") as f:
                            manifest_json = json.load(f)
                            if "variant" in manifest_json:
                                self.sw_variant_map = manifest_json["variant"]
                            if "artefact_type" in manifest_json:
                                self.compress_type = manifest_json["artefact_type"]

                    if "old" in input_array_list[key]:
                        with open(input_array_list[key]["old"], "r") as f:
                            old_manifest_json = json.load(f)
                            if "variant" in old_manifest_json:
                                self.sw_variant_old_map = old_manifest_json["variant"]

                    continue

                if "new" in input_array_list[key]:
                    if os.path.exists(input_array_list[key]["new"]):
                        logging.info("copy file from " + input_array_list[key]["new"] + " to ==> " + target_path)
                        shutil.copy(input_array_list[key]["new"], target_path)

            


            logging.info(output_list)
            logging.info("-------------step2 end generate packages-------------")
            return True

        except:
            logging.error("generate_new_package error")
            import traceback
            traceback.print_exc()
            return False

    def generate_bsw_package(self, inputpath_list):
        logging.debug("generate_bsw_package")
        bswGenerate = BSWPackageGenerate(self.output_path['path'])
        delta_variant = {
            "old": self.sw_variant_old_map,
            "new": self.sw_variant_map
        }
        return bswGenerate.generate_bsw_package(inputpath_list, delta_variant, self.temporary_path, self.output_path, "delta", ToolVersion)


def main():
    process_command_line(sys.argv[1:])

    logger = logging.getLogger()
    logger.setLevel(logging.DEBUG)

    file_handler = logging.FileHandler('app.log')
    file_handler.setLevel(logging.DEBUG)

    stream_handler = logging.StreamHandler()
    stream_handler.setLevel(logging.DEBUG)

    formatter = logging.Formatter('%(asctime)s - %(levelname)s - %(message)s')
    file_handler.setFormatter(formatter)
    stream_handler.setFormatter(formatter)

    logger.addHandler(file_handler)
    logger.addHandler(stream_handler)

    deltaPkgGenerate = DeltaPackageGenerate()

    nvgenerate_input = []
    if deltaPkgGenerate.loadJsonConfig(options['delta_pkg_generate_config'], nvgenerate_input):
        logging.info("manifest check ok ")
        package_input_list = deltaPkgGenerate.input_path_list
        logging.info(package_input_list)

        deltaPackage_unzip_output_list = {}
        logging.info("-------------step1 start unzip packages-------------")
        old_zip_package = package_input_list[0]
        if not deltaPkgGenerate.unzip_package(old_zip_package, deltaPackage_unzip_output_list,"old"):
            logging.error("old_zip_package Failed")
            sys.exit(1)

        new_zip_package = package_input_list[1]
        if not deltaPkgGenerate.unzip_package(new_zip_package, deltaPackage_unzip_output_list,"new"):
            logging.error("new_zip_package Failed")
            sys.exit(1)

        logging.info("-------------step1 end unzip packages-------------")

        output_list = []
        if not deltaPkgGenerate.generate_new_package(deltaPackage_unzip_output_list, output_list):
            logging.error("generate_new_package Failed")
            sys.exit(1)
        

        if not deltaPkgGenerate.generate_bsw_package(output_list):
            logging.error("generate_bsw_package Failed")
            sys.exit(1)


if __name__ == '__main__':
    main()
