# -*- coding: utf-8 -*-
# !/usr/bin/python3
import logging
import os
import shutil
import sys
import json

###############################################################################
# Generate Horizon Package

class HRPackageGenerate:
    def __init__(self):
        logging.debug("Create PackageGenerate")

    def update_manifset(self,dest_path):
        try:
            logging.debug("creating horizon manifest")
            files = os.listdir(dest_path)
            horizon_install_set = {
                "packages": []
            }

            for file in files:  # Iterate over the list of files.
                package = {
                    "filename": file,  # Store the filename.
                    # Determine the type based on the file extension.
                    "type": "manifest" if file.endswith(".json") else "package" if file.endswith(".zip") else "signature",
                    "full": 1 if "full" in file else 0,  # Check if the filename contains "full".
                    "signed": 1 if "signed" in file else 0  # Check if the filename contains "signed".
                }
                horizon_install_set["packages"].append(package)  # Add the package dictionary to the list in horizon_install_set.

            with open(os.path.join(dest_path, "manifest.json"), "w") as f:
                json.dump(horizon_install_set, f, indent=4)
            pass
            
            return True
        except:
            logging.error("update_manifset error")
            import traceback
            traceback.print_exc()
            return False

    def generate_horizon_package(self, src_path, dest_path, is_backup_pkg):
        '''
        src path: chipcode/j6e_sdk/out/release-gcc_11.4-64/target/product/img_packages
        '''
        logging.debug("generate_horizon_package")

        if not os.path.exists(dest_path):
            os.makedirs(dest_path)

        if hasattr(sys, '_MEIPASS'):
            script_path = sys._MEIPASS
        else:
            script_path = os.path.dirname(os.path.realpath(sys.argv[0]))
        mk_otapackage = script_path + "/horizon/mk_otapackage"
        partition_file = os.path.join(src_path, 'ota_tools', 'j6e-gpt-midtrim.json')
        generate_cmd = [
            mk_otapackage, 'pkg_signed_clone' if is_backup_pkg else 'full_pkg_signed',
            #mk_otapackage, 'full_pkg',
            '--partition_file', partition_file,
            '--ota_process', os.path.join(src_path, 'ota_tools', 'ota_process'),
            '--image_dir', src_path,
            '--prepare_dir',os.path.join(os.path.dirname(dest_path), 'deploy'),
            '--sign_key', os.path.join(src_path, 'ota_tools', 'private_key.pem'),
            '--out_dir', dest_path
        ]
   
        logging.debug(' '.join(generate_cmd))

        if os.system(' '.join(generate_cmd)) != 0:
            logging.error("Error executing mk_otapackage")
            return False

        # create artifact_0 manifest
        shutil.copyfile(partition_file, os.path.join(dest_path,'j6e-gpt-midtrim.json'))

        if not self.update_manifset(dest_path):
            return False

        return True

    def unpack_horizon_package(self, ota_pkg_path , dest_path):
        logging.debug("unpack_horizon_package")

        if not os.path.exists(dest_path):
            os.makedirs(dest_path)

        if hasattr(sys, '_MEIPASS'):
            script_path = sys._MEIPASS
        else:
            script_path = os.path.dirname(os.path.realpath(sys.argv[0]))
        mk_otapackage = script_path + "/horizon/mk_otapackage"

        unpack_cmd = [
            mk_otapackage, 'unpack',
            '--ota_pkg', ota_pkg_path,
            '--out_dir', dest_path
        ]
   
        logging.debug(' '.join(unpack_cmd))

        if os.system(' '.join(unpack_cmd)) != 0:
            logging.error("Error executing mk_otapackage")
            return False

        return True

    def generate_horizon_inc_package(self, deploy_path, prepare_dir, gpt_json_file_path, old_ota_pkg_path, dest_path):

        logging.debug("generate_horizon_inc_package")

        if not os.path.exists(dest_path):
            os.makedirs(dest_path)

        if hasattr(sys, '_MEIPASS'):
            script_path = sys._MEIPASS
        else:
            script_path = os.path.dirname(os.path.realpath(sys.argv[0]))
        mk_otapackage = script_path + "/horizon/mk_otapackage"

        full_pkg_signed_inc_cmd = [
            mk_otapackage, 'full_pkg_signed_inc',
            '--ota_process', deploy_path + "/ota_process",
            '--partition_file', gpt_json_file_path,
            '--image_dir', deploy_path,
            '--old_pkg', old_ota_pkg_path,
            '--diffpatch_dir', script_path + "/horizon",
            '--prepare_dir', prepare_dir,
            '--sign_key', script_path + "/horizon/private_key.pem",
            '--out_dir', dest_path
        ]
        
        logging.debug(' '.join(full_pkg_signed_inc_cmd))

        if os.system(' '.join(full_pkg_signed_inc_cmd)) != 0:
            logging.error("Error executing mk_otapackage")
            return False
        
        if not self.update_manifset(dest_path):
            return False

        return True

    