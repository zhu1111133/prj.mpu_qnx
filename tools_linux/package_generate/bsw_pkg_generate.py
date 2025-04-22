# -*- coding: utf-8 -*-
# !/usr/bin/python3
###############################################################################
# Generate VRTE Package
import codecs
import json
import logging
import os
import shutil
import sys
import zipfile
import datetime

class BSWPackageGenerate:
    def __init__(self, dest_path):
        self.dest_path = dest_path
        self.eths_artefact_num = 0
        self.eths_artefact_list = []
    
        try:
            if not os.path.exists(self.dest_path):
                logging.info("create package path:" + self.dest_path)
                os.mkdir(self.dest_path)
        except:
            logging.error("check path exist error")
            logging.error("------------------------------------------")
            import traceback
            traceback.print_exc()
            logging.error("------------------------------------------")

        self.tar_no = 0

    def generate_vehicle_package(self, package_list, ucm_name_dict):
        self.ucm_name_dict = ucm_name_dict
        signedcontainer_path = self.generate_vehicle_manifest(self.dest_path, package_list)
        package_list.append(self.generate_vehicle_package_artefact(signedcontainer_path, self.dest_path))
        pass

    def generate_vehicle_package_artefact(self, signedcontainer_path, dest_path):
        try:
            vehicle_package_artefact_path = dest_path + "/vehiclepkg"

            # if hasattr(sys, '_MEIPASS'):
            #     signature_templete_path = sys._MEIPASS
            # else:
            #     signature_templete_path = os.path.abspath(os.path.dirname(sys.argv[0]))
            # signature_templete_path += "/manifest/signature.crt"
            # # signature_templete_path = os.path.abspath(os.path.dirname(__file__)) + "/manifest/signature.crt"
            # signature_path = os.path.abspath(os.path.dirname(signedcontainer_path)) + "/signature.crt"

            # logging.info("copy file from " + signature_templete_path + " to " + signature_path)
            # shutil.copyfile(signature_templete_path, signature_path)

            with zipfile.ZipFile(vehicle_package_artefact_path, 'w') as zipfilep:
                logging.debug("add file " + vehicle_package_artefact_path + " ==> " + vehicle_package_artefact_path)
                zipfilep.write(signedcontainer_path, os.path.basename(signedcontainer_path), zipfile.ZIP_DEFLATED)
                # zipfilep.write(signature_path, os.path.basename(signature_path), zipfile.ZIP_DEFLATED)
        except:
            logging.error("------------------------------------------")
            import traceback
            traceback.print_exc()
            logging.error("------------------------------------------")

        return vehicle_package_artefact_path

    def generate_vehicle_manifest(self, dest_path, package_list):

        ucmNameDict = self.ucm_name_dict

        ucmProcessing = []

        for package in package_list:
            ucmInfo = {
                "ucm": ucmNameDict[os.path.basename(package)],
                "softwarePackageStep": [
                    {
                        "activationSwitch": True,
                        "process": os.path.basename(package),
                        "transfer": [
                            {
                                "storing": "none",
                                "softwarePackage": [
                                    {
                                        "name": os.path.basename(package),
                                        "size": os.path.getsize(package)
                                    }
                                ]
                            }
                        ]
                    }
                ]
            }
            ucmProcessing.append(ucmInfo.copy())

        vehicle_package_manifest = {
            "estimatedDurationOfCampaign": 13493.00,
            "minimumSupportedUcmMasterVersion": "4.0.0.1234565",
            "maximumSupportedUcmMasterVersion": "4.0.0_vendor specific;13",
            "ucm": [
                "HouseKeeping"
            ],
            "driverNotification": [
                {
                    "approvalRequired": True,
                    "notificationState": "activate"
                },
                {
                    "approvalRequired": True,
                    "notificationState": "cancel"
                },
                {
                    "approvalRequired": True,
                    "notificationState": "finish"
                },
                {
                    "approvalRequired": True,
                    "notificationState": "process"
                },
                {
                    "approvalRequired": True,
                    "notificationState": "rollBack"
                },
                {
                    "approvalRequired": True,
                    "notificationState": "transfer"
                }
            ],
            "ucmMasterFallback": [
                "UCM_MASTER_FALLBACK_ID_1",
                "UCM_MASTER_FALLBACK_ID_2",
                "UCM_MASTER_FALLBACK_ID_3",
                "UCM_MASTER_FALLBACK_ID_4"
            ],
            "rolloutQualification": [
                {
                    "safetyPolicy": ["none", "car_parked", "windows_up"],
                    "ucmProcessing": ucmProcessing
                }
            ]
        }

        vehicle_package_manifest_path = dest_path + '/vehicle_package_manifest.json'

        with open(vehicle_package_manifest_path, 'w', encoding='utf8', newline='\r\n') as file:
            json.dump(vehicle_package_manifest, file, ensure_ascii=False, indent=1)

        signedcontainer_path = dest_path + '/signedcontainer'
        with zipfile.ZipFile(signedcontainer_path, "w") as zipfilep:
            zipfilep.write(vehicle_package_manifest_path, os.path.relpath(vehicle_package_manifest_path, dest_path))

        return signedcontainer_path

    def get_total_size_with_unzipped(self, zip_file_path):
        """Returns the total size of a zip file after unzipping."""
        with zipfile.ZipFile(zip_file_path, 'r') as zip_file:
            total_size = sum(info.file_size for info in zip_file.infolist())
        return total_size


    def get_max_file_size_with_unzipped(self, zip_file_path):
        """Returns the size of the largest file in a zip file after unzipping."""
        max_size = 0
        with zipfile.ZipFile(zip_file_path, 'r') as zip_file:
            for info in zip_file.infolist():
                if info.file_size > max_size:
                    max_size = info.file_size
        return max_size

    def calculate_total_size(self, path, unzip_cal=False):
        total_size = 0

        for root, _, files in os.walk(path):
            for file in files:
                file_path = os.path.join(root, file)
                
                if unzip_cal and zipfile.is_zipfile(file_path):
                    total_size += self.get_total_size_with_unzipped(file_path)
                else:
                    total_size += os.path.getsize(file_path)

        return total_size

    def calculate_max_file_size(self, path, unzip_cal=False):
        max_size = 0

        for root, _, files in os.walk(path):
            for file in files:
                file_path = os.path.join(root, file)

                if unzip_cal and zipfile.is_zipfile(file_path):
                    file_size = self.get_max_file_size_with_unzipped(file_path)
                else:
                    file_size = os.path.getsize(file_path)

                if file_size > max_size:
                    max_size = file_size

        return max_size

    def create_eth_software_artefact(self, src_path, num, name):

        logging.info("create_eth_software_artefact: " + src_path)
        eth_artefact = self.dest_path + "/artefact_" + str(num)
        try:
            if not os.path.exists(eth_artefact):
                logging.info("create package path:" + eth_artefact)
                os.mkdir(eth_artefact)

            zipinfo = {}

            # artefact_1
            ethinfo = {}
            with open(src_path + '/manifest.json') as f:
                ethinfo = json.load(f)
            for eth in ethinfo['packages']:
                logging.info("copy : filename=" + eth["filename"] + " to " + eth_artefact)
                shutil.copy(src_path + "/" + eth["filename"], eth_artefact + "/" + eth["filename"])

            shutil.copy(src_path + '/manifest.json', eth_artefact + '/manifest.json')

            totalsize = self.calculate_total_size(eth_artefact)

            artifact = {
                "artifact_package_size": totalsize,
                "artifact_security": {
                },
                "artifact_address":"artefact_" + str(num),
                "artifact_type": name
            }
            self.eths_artefact_list.append(artifact)

            zipinfo["artifact_number"] = len(self.eths_artefact_list)
            zipinfo["artifacts"] = self.eths_artefact_list

            totalsize = self.calculate_total_size(self.dest_path)
            zipinfo["totalsize"] = totalsize

            self.generate_software_manifest_bsw(self.dest_path, zipinfo)
            return self.generate_software_zip(self.dest_path, self.dest_path, zipinfo)

        except:
            logging.error("check path exist error")
            logging.error("------------------------------------------")
            import traceback
            traceback.print_exc()
            logging.error("------------------------------------------")


    def generate_software_zip(self, src_path, dest_path, zipinfo):
        logging.info("generate_software_zip:" + src_path)
        file_list = []
        for root, dirs, files in os.walk(src_path):
            for file in files:
                file_list.append(os.path.join(root, file))

        app_temp_path = os.path.dirname(dest_path) + "/app_tmp/"
        # create temp for app dir
        if not os.path.exists(app_temp_path):
            logging.info("create temp path:" + app_temp_path)
            os.mkdir(app_temp_path)

        zip_path = app_temp_path + "/" + os.path.basename(dest_path)

        with zipfile.ZipFile(zip_path, 'w') as zipfilep:
            for file in file_list:
                logging.debug("add file " + file + " ==> " + zip_path)
                zipfilep.write(file, os.path.relpath(file, src_path), zipfile.ZIP_DEFLATED)
        return zip_path

    def create_artefact_bsw(self, src_folder, des_folder, is_delta = False, max_new_img_size = 0):
        logging.debug("create_artefact_bsw: " + src_folder)
        zipinfo = {}

        if is_delta:
            # for delta pkg, pass in new package's max image size
            totalsize = max_new_img_size
        else:
            # now horizon extracts and writes images one by one, no need to calculate the size of all images.
            # just in case, we only calculate the size of the largest image.
            # totalsize = self.calculate_total_size(src_folder, True)
            totalsize = self.calculate_max_file_size(src_folder, True)

        shutil.move(src_folder, des_folder + "/artefact_0")
        zipinfo["artifact_address"] = "artefact_0"
        zipinfo["totalsize"] = totalsize
        logging.debug("move from " + src_folder + " => " + des_folder + "/artefact_0")
        return zipinfo

    def generate_software_package_bsw(self, src_path, name, is_delta = False, max_new_img_size = 0):
        logging.info("------------------generate_software_package_bsw-----------------------")
        try:
            if not os.path.exists(self.dest_path):
                logging.info("create package path:" + self.dest_path)
                os.mkdir(self.dest_path)

            zipinfo = {}
            zipinfo = self.create_artefact_bsw(src_path, self.dest_path, is_delta, max_new_img_size)

            totalsize = self.calculate_total_size(self.dest_path, True)
            artifact_list = []

            artifact = {
                "artifact_package_size": totalsize,
                "artifact_security": {
                },
                "artifact_address":zipinfo["artifact_address"],
                "artifact_type": name,
                "enableclone": 0,
                "enablerollback": 1
            }
            artifact_list.append(artifact)
            zipinfo["artifact_number"] = len(artifact_list)
            zipinfo["artifacts"] = artifact_list

            self.generate_software_manifest_bsw(self.dest_path, zipinfo)
            return self.generate_software_zip_bsw(self.dest_path, self.dest_path, zipinfo)

        except:
            logging.error("check path exist error")
            logging.error("------------------------------------------")
            import traceback
            traceback.print_exc()
            logging.error("------------------------------------------")
            sys.exit(1)
            

    def generate_software_zip_bsw(self, src_path, dest_path, zipinfo):
        logging.info("------------------generate_software_zip_bsw-----------------------")
        file_list = []
        for root, dirs, files in os.walk(src_path):
            for file in files:
                file_list.append(os.path.join(root, file))

        zip_path = dest_path + "/" + os.path.basename(dest_path)

        with zipfile.ZipFile(zip_path, 'w') as zipfilep:
            for file in file_list:
                logging.debug("add file " + file + " ==> " + zip_path)
                zipfilep.write(file, os.path.relpath(file, src_path), zipfile.ZIP_DEFLATED)
        return zip_path

    def generate_software_manifest_bsw(self, dest_path, zipinfo):
        manifest_json = {}

        update_manifest = {
            "action": "install",
            "artifact_number": zipinfo["artifact_number"],
            "artifacts": zipinfo["artifacts"],
            "totalsize": zipinfo["totalsize"],
            "enableclone": 0,
            "enablerollback": 1
        }
        manifest_json["update_manifest"] = update_manifest

        with open(dest_path + '/manifest.json', 'w') as file:
            json.dump(manifest_json, file, indent=4, ensure_ascii=False)

    pass

    def generate_bsw_mainfest(self, inputpath_list, sw_variant_map,temp_path, upgrade_type, version):
        totalsize = 0
        manifest_json = {}
        try:
            for file in inputpath_list:
                totalsize += os.path.getsize(file)

            manifest_json["totalsize"] = totalsize
            manifest_json["create_date"] = str(datetime.datetime.now())
            manifest_json["manifest_version"] = version
            manifest_json["variant"] = sw_variant_map
            manifest_json["upgrade_type"] = upgrade_type
            manifest_json["enableclone"] = 0
            manifest_json["enablerollback"] = 1
            manifest_json["otaAutoReset"] = 1

            bsw_mainifest_path = temp_path + '/manifest.json'
            with open(bsw_mainifest_path, 'w') as file:
                json.dump(manifest_json, file, indent=4, ensure_ascii=False)
            inputpath_list.append(bsw_mainifest_path)
        except:
            logging.error("------------------------------------------")
            import traceback
            traceback.print_exc()
            logging.error("------------------------------------------")
            return False
        return True

    def generate_bsw_package(self, inputpath_list, sw_variant_map,temp_path, output_path_map, upgrade_type,version):
        logging.info("================step 3 generate bsw package Start =====================")
        try:
            if self.generate_bsw_mainfest(inputpath_list, sw_variant_map,temp_path, upgrade_type,version):
                zipfile_path = output_path_map['path'] + "/" + output_path_map['name']

                with zipfile.ZipFile(zipfile_path, 'w') as zipfilep:
                    for file in inputpath_list:
                        logging.debug("add file " + file + " ==> " + zipfile_path)
                        zipfilep.write(file, os.path.basename(file), zipfile.ZIP_DEFLATED)
            else:
                logging.error("Generate manifest error")
        except:
            logging.error("------------------------------------------")
            import traceback
            traceback.print_exc()
            logging.error("------------------------------------------")
            return False

        logging.info("================step 3 generate bsw package End =====================")
        return True