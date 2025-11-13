# ==============================================================================
# C O P Y R I G H T
# ------------------------------------------------------------------------------
# Copyright (c) 2023 by Robert Bosch GmbH. All rights reserved.
#
# The reproduction, distribution and utilization of this file as
# well as the communication of its contents to others without express
# authorization is prohibited. Offenders will be held liable for the
# payment of damages. All rights reserved in the event of the grant
# of a patent, utility model or design.
# ==============================================================================

from conan import ConanFile
from conan.tools.env import VirtualBuildEnv
from conan.tools.files import copy
import os
import shutil
import stat

class Mpc4MpuConanfile(ConanFile):
    name = "mpc4_mpu"
    settings = "os", "compiler", "arch", "build_type"

    def requirements(self):
        self.requires("prp-class1-sdk-package-conan2/21.0.0@vrte-ci-prj13/stable")
        self.requires("prp-class1-target-package-conan2/21.0.0@vrte-ci-prj13/stable")
        #self.requires("prp-class1-dev-package-conan2/21.0.0@vrte-ci-prj13/stable")
        self.requires("vrteb-conan2/r25-07@vrte-ci-prj13/tools")

    def generate(self):
        # Set environment variable with package path
        buildenv = VirtualBuildEnv(self)
        vrte_tool_path = self.dependencies["vrteb-conan2"].package_folder
        buildenv.environment().define("VRTE_TOOL_ROOT", vrte_tool_path + "/Tools")
        vrte_target_path = self.dependencies["prp-class1-target-package-conan2"].package_folder
        buildenv.environment().define("VRTE_TARGET_ROOT", vrte_target_path)
        buildenv.generate()

        # Fix permissions for all files in Tools/cmake/bin
        cmake_bin_path = os.path.join(vrte_tool_path, "Tools", "cmake", "bin")
        if os.path.exists(cmake_bin_path):
            for root, dirs, files in os.walk(cmake_bin_path):
                for file in files:
                    file_path = os.path.join(root, file)
                    os.chmod(file_path, stat.S_IRWXU | stat.S_IRGRP | stat.S_IXGRP | stat.S_IROTH | stat.S_IXOTH)

        # Fix permissions for all files in Tools/vrteb/bin
        vrte_bin_path = os.path.join(vrte_tool_path, "Tools", "vrteb", "bin")
        if os.path.exists(vrte_bin_path):
            for root, dirs, files in os.walk(vrte_bin_path):
                for file in files:
                    file_path = os.path.join(root, file)
                    os.chmod(file_path, stat.S_IRWXU | stat.S_IRGRP | stat.S_IXGRP | stat.S_IROTH | stat.S_IXOTH)

        # Fix permissions for all files in Tools/java_jre/bin
        java_bin_path = os.path.join(vrte_tool_path, "Tools", "java_jre", "bin")
        if os.path.exists(java_bin_path):
            for root, dirs, files in os.walk(java_bin_path):
                for file in files:
                    file_path = os.path.join(root, file)
                    os.chmod(file_path, stat.S_IRWXU | stat.S_IRGRP | stat.S_IXGRP | stat.S_IROTH | stat.S_IXOTH)

        # Fix permissions for all files in Tools/java_jre/lib
        java_lib_path = os.path.join(vrte_tool_path, "Tools", "java_jre", "lib")
        if os.path.exists(java_lib_path):
            for root, dirs, files in os.walk(java_lib_path):
                for file in files:
                    file_path = os.path.join(root, file)
                    os.chmod(file_path, stat.S_IRWXU | stat.S_IRGRP | stat.S_IXGRP | stat.S_IROTH | stat.S_IXOTH)

        # Fix permissions for all files in Tools/vrte_fs_processor_cli
        vrte_fs_path = os.path.join(vrte_tool_path, "Tools", "vrte_fs_processor_cli")
        if os.path.exists(vrte_fs_path):
            for root, dirs, files in os.walk(vrte_fs_path):
                for file in files:
                    file_path = os.path.join(root, file)
                    os.chmod(file_path, stat.S_IRWXU | stat.S_IRGRP | stat.S_IXGRP | stat.S_IROTH | stat.S_IXOTH)

    #def generate(self):
        # Copy content of the package folder for j6bsdk_complete
        #src_conan_package = self.dependencies["prp-class1-test-package"].package_folder
        #dst_build_folder = os.path.join(self.build_folder, "vrte")
        #copy(self, "*", src=src_conan_package, dst=dst_build_folder, excludes=["conaninfo.txt", "conanmanifest.txt"])
