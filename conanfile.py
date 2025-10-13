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
import os
import shutil

class Mpc4MpuConanfile(ConanFile):
    name = "mpc4_mpu"
    settings = "os", "compiler", "arch", "build_type"

    #def requirements(self):
        #self.requires("prp-class1-test-package/20.0.0@vrte-ci-prj13/stable")
        #self.requires("prp-class1-sdk-package-conan2/20.2.0@vrte-ci-prj13/stable")

    #def generate(self):
        # Copy content of the package folder for j6bsdk_complete
        #src_conan_package = self.dependencies["prp-class1-test-package"].package_folder
        #dst_build_folder = os.path.join(self.build_folder, "vrte")
        #copy(self, "*", src=src_conan_package, dst=dst_build_folder, excludes=["conaninfo.txt", "conanmanifest.txt"])
