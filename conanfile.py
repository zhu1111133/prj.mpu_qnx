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

