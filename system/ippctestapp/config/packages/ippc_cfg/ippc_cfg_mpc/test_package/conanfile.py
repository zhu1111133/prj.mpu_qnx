__copyright__ = """
==============================================================================
 @copyright (c) 2024-2025 by Robert Bosch GmbH. All rights reserved.

 The reproduction, distribution and utilization of this file as
 well as the communication of its contents to others without express
 authorization is prohibited. Offenders will be held liable for the
 payment of damages and can be prosecuted. All rights reserved particularly
 in the event of the grant of a patent, utility model or design.
==============================================================================
"""
import os

from conan import ConanFile
from conan.tools.build import cross_building
from conan.tools.cmake import CMake, CMakeDeps, CMakeToolchain, cmake_layout


class IppcCfgMpcTestConan(ConanFile):
    settings = "os", "compiler", "build_type", "arch"

    def requirements(self):
        self.requires(self.tested_reference_str)

    def generate(self) -> None:
        tc = CMakeToolchain(self, generator="Ninja")
        tc.user_presets_path = False
        tc.generate()

        cmakedeps = CMakeDeps(self)
        cmakedeps.build_context_activated.append("bit")
        cmakedeps.build_context_build_modules.append("bit")
        cmakedeps.build_context_activated.append("sca_configuration")
        cmakedeps.generate()

    def build(self):
        cmake = CMake(self)
        cmake.configure()
        cmake.build()

    def test(self):
        if not cross_building(self):
            self.run(f".{os.sep}pkgtest")

    def layout(self):
        cmake_layout(self)
