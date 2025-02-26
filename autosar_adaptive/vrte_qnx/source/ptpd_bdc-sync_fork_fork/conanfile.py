#!/usr/bin/env python3
#=====================================================================================
# C O P Y R I G H T
#-------------------------------------------------------------------------------------
# (c) [2021-2024] Robert Bosch GmbH and ETAS GmbH. All rights reserved.
#
# The reproduction, distribution and utilization of this file as
# well as the communication of its contents to others without express
# authorization is prohibited. Offenders will be held liable for the
# payment of damages. All rights reserved in the event of the grant
# of a patent, utility model or design.
#=====================================================================================

from conans import ConanFile, CMake
import os
import pathlib

CONAN_USER = "vrte-ci-prj10"

class PTPDaemonConan(ConanFile):
    name = "tsync-ptp-daemon"
    description = "The PTP Daemon OSS module with AUTOSAR protocol extensions, part of xAAP Adaptive Time Synchronization."
    license = "BSD-2-Clause"
    url = "https://dev.azure.com/bosch-denso-common/VRTE-TimeManagement/_git/ptpd"

    # Settings must relate to ~/.conan/settings.yml and be a subset, are parameterized by the profile
    settings = "os", "arch", "compiler"
    # generators maintained in base class

    # Add vrte base logic
    python_requires = f"vrte-conan-base/1.8.1@vrte-ci/stable"
    python_requires_extend = "vrte-conan-base.VRTEBase"

    options = {
        "safety": [True, False]
    }

    default_options = {
        "safety": False
    }

    def config_options(self):
        if self.settings.os == "Linux":
            del self.options.safety

    #########################################################################################

    def requirements(self):
        self.requires(f"vrte_crc_lib/3.3.4@{CONAN_USER}/stable")
        self.requires(f"tsync-ptp-lib/6.0.3@{CONAN_USER}/stable")

    def build(self):
        cmake = CMake(self)
        cmake.verbose = True
        cmake.configure(
            source_folder=".", build_folder=self._build_dir
        )
        cmake.build()
        cmake.install()

    def package(self):
        """ Conan package method. """
        #super().package()
        self.copy(pattern=f"deployment-ruleset-{self.name}.yaml", dst="integration", src="integration", keep_path=False)
        self.copy("*", dst="./rb-aptpd2/bin", src="./_bin/bin/", keep_path=True)
        self.copy("*", dst="./share", src="./_bin/share", keep_path=True)
        self.copy("COPYRIGHT", src="./", dst="./", keep_path=True)

    def export(self):
        self.copy("spdx/ptpd.spdx.yaml")

    def source(self):
        git = tools.Git()
        git.clone(self.url)
