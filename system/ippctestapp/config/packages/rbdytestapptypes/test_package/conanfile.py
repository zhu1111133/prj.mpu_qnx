"""
   Copyright (C) 2025 Robert Bosch GmbH.
   The reproduction, distribution and utilization of this file as well
   as the communication of its contents to others without express
   authorization is prohibited. Offenders will be held liable for the
   payment of damages. All rights reserved in the event of the grant of
   a patent, utility model or design.
"""

# Copyright (C) 2024 Robert Bosch GmbH.
# The reproduction, distribution and utilization of this file as
# well as the communication of its contents to others without
# express authorization is prohibited. Offenders will be held
# liable for the payment of damages. All rights reserved in the
# event of the grant of a patent, utility model or design.

import os

from conan import ConanFile
from conan.tools.cmake import CMake, CMakeDeps, CMakeToolchain
#from conans import tools


class ExampleTestConan(ConanFile):
    settings = "os", "compiler", "build_type", "arch"

    #def build_requirements(self) -> None:
    #    if self.settings.compiler == "ghsarm":
    #        self.build_requires("GhsArm/202214@acp/testing")
        # if self.settings.compiler == "ti-arm-clangllvm":
        #     self.build_requires("ti-arm-clangllvm/3.2.0.LTS@acp/stable")

    #def requirements(self):
    #    self.requires(self.tested_reference_str)

    #def generate(self) -> None:
    #    tc = CMakeToolchain(self, generator="Ninja")
    #    tc.user_presets_path = False
    #    tc.generate()

    #    cmakedeps = CMakeDeps(self)
        #cmakedeps.build_context_activated.append("bit")
        #cmakedeps.build_context_build_modules.append("bit")
    #    cmakedeps.build_context_activated.append("sca_configuration")
    #    cmakedeps.generate()

    #def build(self):
    #    cmake = CMake(self)
    #    cmake.configure()
    #    cmake.build()

    #def test(self):
    #    if not tools.cross_building(self):
    #        self.run(f".{os.sep}pkgtest")
