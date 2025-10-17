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
from conan.tools.env import Environment
import os

class Mpc4MpuConanfile(ConanFile):
    name = "mpc4_mpu"
    settings = "os", "compiler", "arch", "build_type"

    def requirements(self):
        self.requires("qnx_toolchain/0.5.0@horizon_sdk/release")

    def generate(self):
        # Get the path to the qnx_toolchain package
        qnx_dep = self.dependencies["qnx_toolchain"]
        qnx_package_path = qnx_dep.package_folder
        
        # Create environment variable
        env = Environment()
        env.define("QNX_TOOLCHAIN_PATH", qnx_package_path)
        env.vars(self).save_script("qnxsdp_setup.sh")
        
        # Append call to qnxsdp-env.sh to the generated script
        qnxsdp_env_path = os.path.join(qnx_package_path, "qnxsdp-env.sh")
        with open("qnxsdp_setup.sh", "a") as f:
            f.write(f"\n# Source QNX SDP environment\n")
            f.write(f"source {qnxsdp_env_path}\n")
