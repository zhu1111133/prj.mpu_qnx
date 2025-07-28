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

CONAN_USER = "vrte-ci-prj10"

class LogDltLibConan(ConanFile):
    name = "log-dlt-lib"
    description = "DLT User Library from COVESA DLT, meant for use by non-AUTOSAR components"
    license = "MPL-2.0"
    url = "https://bosch-denso-common@dev.azure.com/bosch-denso-common/VRTE-DevelopmentSupport/_git/dev-aap-dlt"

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

    def build_requirements(self):
        self.build_requires(
            f"googletest-vrte/1.12.8@{CONAN_USER}/stable", force_host_context=True)

    def build(self):
        super().build(definitions={
            "DLT_IPC": "FIFO",
            "WITH_ARA_EXEC_REPORT": "OFF",
            "WITH_BOSCH_CFG": "OFF",
            "WITH_DLT_CONSOLE": "OFF",
            "WITH_DLT_DAEMON": "OFF",
            "WITH_DLT_LIB": "ON",
            "WITH_DLT_PKGCONFIG": "ON",
            "WITH_DLT_UNIT_TESTS": "OFF",
        })

    def package(self):
        self.copy("*", src=self._bin_dir,
                  excludes=('**/lib/*', '**/include/*'))
        self.copy("dlt_user_shared_cfg.h", dst="include/dlt", src=("src/shared"))
        self.copy("dlt_user_shared.h", dst="include/dlt", src=("src/shared"))
        self.copy(pattern=f"deployment-ruleset-{self.name}.yaml",
                  dst="integration", src="integration", keep_path=False)

    def export(self):
        self.copy("spdx/dlt-daemon.spdx.yaml")

    def source(self):
        git = tools.Git()
        git.clone(self.url)
