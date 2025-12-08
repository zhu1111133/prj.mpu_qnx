"""
   Copyright (C) 2025 Robert Bosch GmbH.
   The reproduction, distribution and utilization of this file as well
   as the communication of its contents to others without express
   authorization is prohibited. Offenders will be held liable for the
   payment of damages. All rights reserved in the event of the grant of
   a patent, utility model or design.
"""

from conan import ConanFile
from conan.tools.cmake import CMake, cmake_layout, CMakeToolchain
import os

class IppcConan(ConanFile):
    name = "ippc"
    version = "1.0.0"
    license = "Proprietary"
    description = "IPPC library for GHS and QCC"
    url = "https://github.boschdevcloud.com/mpc4/prj.mpu_qnx"

    settings = "os", "arch", "compiler", "build_type"
    exports_sources = "src/*", "inc/*", "CMakeLists.txt"
    generators = "CMakeDeps"

    def requirements(self):
        self.requires("qnx_toolchain/0.6.0@horizon_sdk/release")

    def layout(self):
        cmake_layout(self)

    def generate(self):
        tc = CMakeToolchain(self)

        # Locate the toolchain file inside qnx_toolchain package
        qnx = self.dependencies["qnx_toolchain"]
        toolchain_file = os.path.join(qnx.package_folder, "toolchain-qcc.cmake")

        # Tell CMake to use QCC toolchain
        tc.variables["CMAKE_TOOLCHAIN_FILE"] = toolchain_file

        tc.generate()

    def build(self):
        cmake = CMake(self)
        cmake.configure()
        cmake.build()

    def package(self):
        cmake = CMake(self)
        cmake.install()

    def package_info(self):
        self.cpp_info.libs = ["ippc"]


    
