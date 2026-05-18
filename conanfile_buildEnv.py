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
from conan.tools.files import copy
from conan.tools.cmake import CMake, CMakeToolchain, CMakeDeps
import os

class Mpc4MpuConanfile(ConanFile):
    name = "mpc4_mpu"
    settings = "os", "compiler", "arch", "build_type"

    # contains the name of the variant used for build folder and preset
    variant_name = ""

    def requirements(self):
        if self.conf.get("user.mpc4_mpu:target_build_enabled", False):
            #integrate QNX toolchain
            self.requires("qnx_build_tools_arm/8.0.2.1.0.1.02206t202512102320l-2@compiler-team/qoshrop_exp_c2_release")

            # integrate VRTE packages: SDK, target and VRTEB
            self.requires("prp-class1-sdk-package-conan2/23.0.0@vrte-ci-prj13/stable")
            self.requires("prp-class1-target-package-conan2/23.0.0@vrte-ci-prj13/stable")
            self.requires("vrteb-conan2/r26-01@vrte-ci-prj13/tools")

    def generate(self):
        if self.conf.get("user.mpc4_mpu:target_build_enabled", False):
            ### QNX toolchain integration ###
            # Get the path to the qnx_toolchain package
            qnx_dep = self.dependencies["qnx_build_tools_arm"]
            qnx_package_path = os.path.join(qnx_dep.package_folder, "qos802")
            
            # Generate script qnxsdp_setup.sh
            qnxsdp_env_path = os.path.join(qnx_package_path, "qnxsdp-env.sh")
            with open("qnxsdp_setup.sh", "w") as f:
                f.write(f"#!/bin/bash\n")
                f.write(f"# QNX toolchain setup\n")
                f.write(f"export QNX_TOOLCHAIN_PATH=\"{qnx_package_path}\"\n")
                f.write(f"# Source QNX SDP environment\n")
                f.write(f"source {qnxsdp_env_path}\n")

            ### VRTE integration ###
            vrte_tool_path = self.dependencies["vrteb-conan2"].package_folder + "/tools"
            vrte_sdk_path = self.dependencies["prp-class1-sdk-package-conan2"].package_folder
            vrte_target_path = self.dependencies["prp-class1-target-package-conan2"].package_folder
            with open("vrte_setup.sh", "w") as f:
                f.write(f"#!/bin/bash\n")
                f.write(f"# VRTE environment setup\n")
                f.write(f"export VRTE_SDK_PATH=\"{vrte_sdk_path}\"\n")
                f.write(f"export VRTE_TOOL_ROOT=\"{vrte_tool_path}\"\n")
                f.write(f"export VRTE_TARGET_ROOT=\"{vrte_target_path}\"\n")
