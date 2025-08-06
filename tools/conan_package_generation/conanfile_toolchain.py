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

from conans import tools
from conan import ConanFile
import os

latest_tag=tools.get_env("LATEST_GIT_TAG")
class J6EToolChainConanfile(ConanFile):
    name = "J6EToolChain"
    version = latest_tag # if needed or no tag available, this can be set also manually
    settings = "os", "compiler", "arch", "build_type"

    def package(self):
        sdk_root_path = "../../chipcode/j6e_sdk/out/debug-gcc_12.2-64"
        toolchain_root_path = "../../chipcode/j6e_sdk/out/host/toolchain"
        self.copy("*", dst=".", src=os.path.join(toolchain_root_path, "arm-gnu-toolchain-12.2.rel1-x86_64-aarch64-none-linux-gnu"))
        self.copy("*.so*", dst="rootfs/usr/lib", src=os.path.join(sdk_root_path, "target/deploy/rootfs/usr/lib"), excludes="*libcryptsetup.so*") # Libs needed for core dump analysis
        self.copy("ld-linux-aarch64.so.1", dst="rootfs/lib", src=os.path.join(sdk_root_path, "target/deploy/rootfs/usr/lib")) # Lib is expected at a different location
        self.copy("*", dst="conan/conan_profiles", src="conan_profiles")
        self.copy("conanfile_toolchain.py", dst="conan", src=".")
        self.copy("make_toolchain_package.sh", dst="conan", src=".")

    def package_info(self):
        self.cpp_info.system_libs.append("m")
        self.cpp_info.system_libs.append("rt")
        self.cpp_info.system_libs.append("pthread")
        self.cpp_info.system_libs.append("dl")

        bindir = os.path.join(self.package_folder, "bin")
        
        cc = os.path.join(bindir,  "aarch64-none-linux-gnu-gcc")
        cxx = os.path.join(bindir, "aarch64-none-linux-gnu-g++")

        self.output.info("Creating CC env var with: " + cc)
        self.buildenv_info.define("CC", cc)

        self.output.info("Creating CXX env var with: " + cxx)
        self.buildenv_info.define("CXX", cxx)

        self.cpp_info.resdirs.append("rootfs")

        # TODO: Remove after conan 2.0 is released
        self.env_info.CC = cc
        self.env_info.CXX = cxx