########################################################################################################################
#
# \copyright  (c) 2021 Robert Bosch GmbH. All rights reserved.
#
########################################################################################################################

# This script is executed in the CX pipline.

import os
import shutil
from com.create_qnx_qcow2_image import calculate_num_sectors
from com.create_qnx_qcow2_image import create_qnx_qcow2_image

# global variables
PARTITION_SIZE_MB = 512


class ImageBuilder:

    # internal part

    # Returns a list of folders
    #
    # @return a list of folders for the rootfs
    def get_list_of_folders(self):
        folders = [
                    "/opt",
                    "/opt/vrte",
                    "/opt/vrte/bin",
                    "/opt/vrte/lib",
                    "/opt/vrte/etc",
                    "/opt/vrte/etc/config",
                    "/opt/vrte/rb-com/etc/ecu-cfg/ar-20-11",
                    "/opt/vrte/usr",
                    "/opt/vrte/usr/lib",
                    "/opt/vrte/os-addons",
                    "/opt/vrte/os-addons/bin",
                    "/opt/sim",
                    "/opt/sim/etc",
                    ]
        return folders

    # TODO uses knowledge about qnx sdk internal structure refactor
    # Returns a list of filepaths for rootfs
    #
    # @return a list of filepaths for the rootfs
    def get_list_for_root_fs(self, source_IpConfigPath):
        # source paths
        source_QNX          = self.source_qnx
        source_QNXUsrLib    = os.path.join(source_QNX, "usr", "lib")
        source_QNXLib       = os.path.join(source_QNX, "lib")
        source_QNXSbin      = os.path.join(source_QNX, "sbin")
        source_common       = self.source_common

        rootfs_listlist = [
            # lib
            (
                "/opt/vrte/lib",
                [
                    # QNX libs
                    (source_QNXUsrLib,  "libc++.so.1",              False, False),
                    (source_QNXLib,     "libstdc++.so.6",           False, False),
                    (source_QNXLib,     "libcatalog.so.1",          False, False),
                ]
            ),
            # etc
            (
                "/opt/vrte/etc",
                [
                    # startup.sh
                    (source_common, "startup.sh", True, False),
                ]
            ),
            # sys add on
            (
                "/opt/vrte/os-addons/bin",
                [
                    (source_QNXSbin, "mqueue", True, False),
                ]
            ),
            # opt sim etc
            (
                "/opt/sim/etc",
                [
                    # startup.sh
                    (source_IpConfigPath, "config", False, False),
                ]
            )
        ]
        return rootfs_listlist

    def transform_data(self, in_data):
        """transform from list of CopyFile objects to data structure used by the functions above from diag FC"""
        hash_map = {}
        for item in in_data:
            src_path = item.src_path
            target_path = item.target_path
            exec_mod = item.exec_mod
            
            src_file = os.path.basename(src_path)
            src_dir = os.path.dirname(src_path)
            target_dir = os.path.dirname(target_path)
            is_tree = False
            if target_dir not in hash_map:
                hash_map[target_dir] = (target_dir, [])
            hash_map[target_dir][1].append((src_dir, src_file, exec_mod, is_tree))
        ret_list = []
        for key in hash_map:
            ret_list.append(hash_map[key])
        return ret_list

    def create_imgs_root_path(self):
        imgs_root_path = self.imgs_root_path
        shutil.rmtree(imgs_root_path, ignore_errors=True)
        os.makedirs(imgs_root_path, exist_ok=True)

    def add_files_to_build_files(self, f_file_object, f_list_of_files):
        # iterate over outer list
        for cur_entry in f_list_of_files:
            destination_path     = cur_entry[0]
            file_list            = cur_entry[1]
            # iterate over inner lists
            for curTuple in file_list:
                source_path     = curTuple[0]
                source_file     = curTuple[1]
                is_executable   = curTuple[2]
                is_tree         = curTuple[3]

                source_filepath      = os.path.join(source_path, source_file)
                destination_filepath = os.path.join(destination_path, source_file)

                f_file_object.write("[uid=0 gid=0 ")
                if(is_executable):
                    f_file_object.write("perms=0755")
                else:
                    f_file_object.write("perms=0644")
                f_file_object.write("] ")
                f_file_object.write(destination_filepath + "=" + source_filepath + "\n")

    def create_build_file(self, buildFileName, pathToIpConfig, inData):
        file_object = open(buildFileName, "w+")

        file_object.write("[num_sectors=%d]\n" % (calculate_num_sectors(PARTITION_SIZE_MB)))
        file_object.write("[-optional]\n")

        list_of_folders = self.get_list_of_folders()
        for folder in list_of_folders:
            file_object.write("[uid=0 gid=0 type=dir dperms=0755] " + folder + "\n")

        self.add_files_to_build_files(file_object, self.get_list_for_root_fs(pathToIpConfig))
        self.add_files_to_build_files(file_object, inData)

        file_object.close()

# public part

    def __init__(self, build_dir, src_common, qnx_sdk_path, arch) -> None:
        self.qnx_sdk_path = qnx_sdk_path
        self.arch = arch
        self.buildDir = build_dir
        self.imgs_root_path = os.path.join(self.buildDir, "_qemuimgs")
        # This is the dir where startup.sh script and perhaps other script is located
        self.source_common       = src_common
        # TODO this uses knowledge about qnx sdk internal structure refactor
        self.source_qnx          = self.qnx_sdk_path + "/target/qnx7/" + self.arch

    def clean_disc_images(self):
        self.create_imgs_root_path()

    def create_image(self, last_ip_num, files_to_include):
        """
        Create qemu disk image with 192.168.111.$last_ip_num and 
        return its path and populate disk image from list of File objects from test_config
        """
        img_machine_path = os.path.join(self.imgs_root_path, str(last_ip_num))
        os.makedirs(img_machine_path, exist_ok=True)
        # TODO network is hard coded here to 192.168.111.x something ok this is also hard coded in the vvc cfg files
        with open(os.path.join(img_machine_path, "config"), "w") as f:
            f.write("NET_IP_ADDRESS_vt0=192.168.111.%d\n" % last_ip_num)
        disc_image_name = os.path.join(img_machine_path, "disk-qemu-%d.qcow2" % last_ip_num)
        build_file_name = os.path.join(img_machine_path, "qnx6fs-%d.bld" % last_ip_num)

        self.create_build_file(build_file_name, img_machine_path, self.transform_data(files_to_include))
        qcow2_image_file_name = disc_image_name
        if not create_qnx_qcow2_image(PARTITION_SIZE_MB, build_file_name, qcow2_image_file_name, self.qnx_sdk_path):
            raise Exception("Image creation failed")
        return disc_image_name
