#!/usr/bin/env python3
# ============================================================================================
# C O P Y R I G H T
# --------------------------------------------------------------------------------------------
# (c) [2021-2024] Robert Bosch GmbH and ETAS GmbH and DENSO CORPORATION. All rights reserved.
#
# The reproduction, distribution and utilization of this file as
# well as the communication of its contents to others without express
# authorization is prohibited. Offenders will be held liable for the
# payment of damages. All rights reserved in the event of the grant
# of a patent, utility model or design.
# ============================================================================================
from os import environ
from conans import ConanFile
from pathlib import Path

CONAN_USER = "vrte-ci-prj10"

class TsyncDaemonConan(ConanFile):
    name = "tsync-daemon"
    description = "AUTOSAR Adaptive Platform Time Synchronization - Daemon"
    license = "scancode-proprietary-license"
    url = "https://bosch-denso-common@dev.azure.com/bosch-denso-common/VRTE-TimeManagement/_git/ara-timesync"
    revision = "auto"
    author = "FUN"

    # Settings must relate to ~/.conan/settings.yml and be a subset, are parameterized by the profile
    settings = "os", "arch", "compiler"
    # generators maintained in base class

    # Add vrte base logic
    python_requires = f"vrte-conan-base/1.8.1@vrte-ci/stable"
    python_requires_extend = "vrte-conan-base.VRTEBase"

    options = {
        "WITH_TSYNC_DAEMON": ["ON", "OFF"],
        "safety": [True, False]
        }

    default_options = {
        "WITH_TSYNC_DAEMON": "ON",
        "safety": False
        }

    def config_options(self):
        if self.settings.os == "Linux":
            del self.options.safety

    def requirements(self):
        self.requires(f"core-types/4.1.6@{CONAN_USER}/stable")
        self.requires(f"exm-executionclient-lib/8.2.2@{CONAN_USER}/stable")
        self.requires(f"flatcfg-lib/5.3.1@{CONAN_USER}/stable")

    def build_requirements(self):
        self.build_requires(
            f"googletest-vrte/1.12.8@{CONAN_USER}/stable", force_host_context=True
        )
        self.build_requires(
            f"flatbuffers/4.2.1@vrte-ci-prj10/stable", force_host_context=True
        )
        self.build_requires(
            f"vrte_fs_processor_cli/10.18.5@vrte-ci/stable"
        )
        self.build_requires(
            f"ctc/1.0.4@{CONAN_USER}/stable", force_host_context=True
        )

    def build(self):
        super().build(
            {
                "WITH_TSYNC_DAEMON": self.options.WITH_TSYNC_DAEMON,
                "WITH_TSYNC_DAEMON_TESTS": environ.get("WITH_TSYNC_DAEMON_TESTS", default="OFF"),
                # WITH_TSYNC_LIB and WITH_TSYNC_PTP_LIB are set to ON for development reasons, since we build their latest
                # iteration and use them in our tests - rather than pulling in the older version as a conan dependency.
                # Both tsync-lib and tsync-ptp-lib will be excluded from being deployed into the package (see package()).
                "WITH_TSYNC_LIB": environ.get("WITH_TSYNC_LIB", default="ON"),
                "WITH_TSYNC_LIB_TESTS": environ.get("WITH_TSYNC_LIB_TESTS", default="OFF"),
                "WITH_TSYNC_PTP_LIB": environ.get("WITH_TSYNC_PTP_LIB", default="ON"),
                "WITH_TSYNC_PTP_LIB_TESTS": environ.get("WITH_TSYNC_PTP_LIB_TESTS", default="OFF"),
                "DO_COVERAGE": environ.get("DO_COVERAGE", default="OFF"),
                "TREAT_WARNINGS_AS_ERRORS": environ.get(
                    "TREAT_WARNINGS_AS_ERRORS", default="OFF"
                ),
            }
        )

    def package(self):
        # Exclude the tsync-lib + tsync-ptp-lib specific files together with tests from the deployed conan package
        self.copy("*", src=self._bin_dir, excludes=("lib", "include", "share", "studioartifacts", "tests"))
        self.copy(
            pattern=f"deployment-ruleset-{self.name}.yaml",
            dst="integration",
            src="integration",
            keep_path=False,
        )
