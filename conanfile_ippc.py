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

    #generators = "CMakeDeps", "CMakeToolchain"

    def requirements(self):
        if self.conf.get("user.mpc4_mpu:target_build_enabled", False):
            self.requires("ippc/0.1.2@ippc/testing")
            #self.requires("ippc_cfg_mpc/0.1.2@ippc_cfg_mpc/testing")
            #self.requires("ippcinterfacetypes/0.1.0@ippcinterfacetypes/testing")

    def generate(self):
        # Generate script ippc_setup.sh
        with open("ippc_setup.sh", "w") as f:
            f.write(f"#!/bin/bash\n")
            f.write(f"# IPPC setup\n")
            f.write(f"export CMAKE_PREFIX_PATH=\"{self.build_folder}\"\n")
            f.write(f"export CMAKE_BUILD_TYPE=\"{str(self.settings.build_type)}\"\n")

        # Generate _build/ippc/ippc-config.cmake which is required for find_package(ippc) in ./system/ippc_app/CMakeLists.txt
        CMakeDeps(self).generate()
