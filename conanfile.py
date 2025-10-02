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

    def requirements(self):
        self.requires("j6bsdk_complete/0.5.0@horizon/develop")

    def generate(self):
        # Copy content of the package folder for j6bsdk_complete
        src_conan_package = self.dependencies["j6bsdk_complete"].package_folder
        dst_build_folder = os.path.join(self.build_folder, "j6b_sdk")
        copy(self, "*", src=src_conan_package, dst=dst_build_folder, excludes=["conaninfo.txt", "conanmanifest.txt"])

        # Copy all modified files into build folder
        src_mod = os.path.join(self.recipe_folder, "chipcode", "j6b_sdk")
        for root, dirs, files in os.walk(src_mod):
            rel_path = os.path.relpath(root, src_mod)
            target_dir = os.path.join(dst_build_folder, rel_path)
            os.makedirs(target_dir, exist_ok=True)
            for file in files:
                shutil.copy2(os.path.join(root, file), os.path.join(target_dir, file))
