#!/usr/bin/env python3
# ==============================================================================================
#  C O P Y R I G H T
# ----------------------------------------------------------------------------------------------
# (c) [2021-2024] by Robert Bosch GmbH and ETAS GmbH and DENSO CORPORATION. All rights reserved.
#
# The reproduction, distribution and utilization of this file as well as the communication of
# its contents to others without express authorization is prohibited. Offenders will be held
# liable for the payment of damages. All rights reserved in the event of the grant of a patent,
# utility model or design.
# ==============================================================================================

from conans import ConanFile, tools

CONAN_USER = "vrte-ci-prj10"

class LogDltDaemonConan(ConanFile):
    name = "log-dlt-daemon"
    description = "DLT Daemon backend process from COVESA DLT, part of xAAP Log&Trace"
    license = "MPL-2.0"
    url = "https://bosch-denso-common@dev.azure.com/bosch-denso-common/VRTE-DevelopmentSupport/_git/dev-aap-dlt"

    # Settings must relate to ~/.conan/settings.yml and be a subset, are parameterized by the profile
    settings = "os", "arch", "compiler"
    # generators maintained in base class

    # Add vrte base logic
    python_requires = f"vrte-conan-base/1.8.1@vrte-ci/stable"
    python_requires_extend = "vrte-conan-base.VRTEBase"

    options = {
        "ARA_VERSION": ["ar-21-11"],
        "safety": [True, False]
    }

    default_options = {
        "ARA_VERSION": "ar-21-11",
        "safety": False
    }

    def config_options(self):
        if self.settings.os == "Linux":
            del self.options.safety

    def requirements(self):
        self.requires(f"core-types/4.1.6@{CONAN_USER}/stable")
        self.requires(f"exm-executionclient-lib/8.2.2@{CONAN_USER}/stable")
        self.requires(f"safe-json-parser-lib/2.4.4@{CONAN_USER}/stable")
        self.requires(f"log-ecucfg-adaptor/4.1.15@{CONAN_USER}/stable")
        self.requires(f"flatcfg-lib/5.3.1@{CONAN_USER}/stable")

    def build_requirements(self):
        self.build_requires(
            f"googletest-vrte/1.12.8@{CONAN_USER}/stable", force_host_context=True)
        self.build_requires(
            f"flatbuffers/4.2.1@{CONAN_USER}/stable", force_host_context=True)

    def build(self):
        super().build(definitions={
            "ARA_VERSION": self.options.ARA_VERSION,
            "DLT_IPC": "FIFO",
            "WITH_ARA_EXEC_REPORT": "ON",
            "WITH_BOSCH_CFG": "ON",
            "WITH_DLT_ADAPTOR": "OFF",
            "WITH_DLT_CONSOLE": "OFF",
            "WITH_DLT_DAEMON": "ON",
            "WITH_DLT_LIB": "ON",
            "WITH_DLT_PKGCONFIG": "OFF",
            "WITH_DLT_UNIT_TESTS": "OFF",
            "WITH_DLT_DAEMON_USE_CONTROL_SOCKET": "OFF",
        })

    def package(self):
        self.copy("*", src=self._bin_dir, excludes=('lib', 'include'))
        self.copy(pattern=f"deployment-ruleset-{self.name}.yaml",
                  dst="integration", src="integration", keep_path=False)

        # self.copy does not copy empty directories
        tools.mkdir("/tmp")

    def export(self):
        self.copy("spdx/dlt-daemon.spdx.yaml")

    def source(self):
        git = tools.Git()
        git.clone(self.url)
