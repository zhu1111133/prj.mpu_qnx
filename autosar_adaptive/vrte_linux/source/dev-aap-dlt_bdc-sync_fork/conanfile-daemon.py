#!/usr/bin/env python3
#=====================================================================================
# C O P Y R I G H T
#-------------------------------------------------------------------------------------
# © [2021-2023] Robert Bosch GmbH and DENSO CORPORATION. All rights reserved.
#
# The reproduction, distribution and utilization of this file as
# well as the communication of its contents to others without express
# authorization is prohibited. Offenders will be held liable for the
# payment of damages. All rights reserved in the event of the grant
# of a patent, utility model or design.
#=====================================================================================

from conans import ConanFile, tools

CONAN_USER = "vrte-ci"

class LogDltDaemonConan(ConanFile):
    name = "log-dlt-daemon"
    description = "DLT Daemon/LT backend process"
    license = "MPL-2.0: Mozilla Public License version 2"
    url = "https://bosch-denso-common@dev.azure.com/bosch-denso-common/VRTE-DevelopmentSupport/_git/dev-aap-dlt"

    # Settings must relate to ~/.conan/settings.yml and be a subset, are parameterized by the profile
    settings = "os", "arch", "compiler"
    # generators maintained in base class

    # Add vrte base logic
    python_requires = f"vrte-conan-base/1.2.0@{CONAN_USER}/tools"
    python_requires_extend = "vrte-conan-base.VRTEBase"

    options = {
        "ARA_VERSION": ["ar-21-11"],
    }
    default_options = {
        "ARA_VERSION": "ar-21-11",
    }

    def requirements(self):
        self.requires(f"core-types/1.4.6@vrte-ci-prj4/testing")
        self.requires(f"exm-executionclient-lib/5.0.11-rc.1@vrte-ci-prj4/testing")
        self.requires(f"safe-json-parser-lib/2.2.6@vrte-ci-prj4/testing")
        self.requires(f"log-ecucfg-adaptor/3.0.6@vrte-ci-prj4/testing")
        self.requires(f"flatcfg-lib/4.0.4@vrte-ci-prj4/testing")

    def build_requirements(self):
        userprj4 = "vrte-ci-prj4"
        self.build_requires(
            "googletest-vrte/1.12.3@vrte-ci-prj4/testing", force_host_context=True)
        self.build_requires(
            "flatbuffers/4.0.3@vrte-ci-prj4/testing", force_host_context=True)

    def build(self):
        super().build(definitions={
            "ARA_VERSION": self.options.ARA_VERSION,
            "DLT_IPC": "FIFO",
            "WITH_ARA_EXEC_REPORT": "ON",
            "WITH_BOSCH_CFG": "ON",
            "WITH_DLT_ADAPTOR": "ON",
            "WITH_DLT_CONSOLE": "ON",
            "WITH_DLT_DAEMON": "ON",
            "WITH_DLT_LIB": "ON",
            "WITH_DLT_PKGCONFIG": "OFF",
            "WITH_DLT_UNIT_TESTS": "OFF",
        })

    def package(self):
        self.copy("*", src=self._bin_dir, excludes=('lib', 'include'))
        self.copy(pattern=f"deployment-ruleset-{self.name}.yaml",
                  dst="integration", src="integration", keep_path=False)

        # self.copy does not copy empty directories
        tools.mkdir("/tmp")

    def source(self):
        git = tools.Git()
        git.clone(self.url)
