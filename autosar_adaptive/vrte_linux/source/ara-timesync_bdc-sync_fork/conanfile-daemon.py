#!/usr/bin/env python3
# =====================================================================================
# C O P Y R I G H T
# -------------------------------------------------------------------------------------
# © [2021-2023] Robert Bosch GmbH and DENSO CORPORATION. All rights reserved.
#
# The reproduction, distribution and utilization of this file as
# well as the communication of its contents to others without express
# authorization is prohibited. Offenders will be held liable for the
# payment of damages. All rights reserved in the event of the grant
# of a patent, utility model or design.
# =====================================================================================

from os import environ
from conans import ConanFile
from pathlib import Path

CONAN_USER = "vrte-ci"

class TsyncDaemonConan(ConanFile):
    name = "tsync-daemon"
    description = "Adaptive Platform Time Synchronisation - Daemon"
    license = "Proprietary"
    url = "https://bosch-denso-common@dev.azure.com/bosch-denso-common/VRTE-TimeManagement/_git/ara-timesync"
    revision = "auto"
    author = "FUN"

    # Settings must relate to ~/.conan/settings.yml and be a subset, are parameterized by the profile
    settings = "os", "arch", "compiler"
    # generators maintained in base class

    # Add vrte base logic
    python_requires = f"vrte-conan-base/1.2.0@{CONAN_USER}/tools"
    python_requires_extend = "vrte-conan-base.VRTEBase"

    options = {"WITH_TSYNC_DAEMON": ["ON", "OFF"]}

    default_options = {"WITH_TSYNC_DAEMON": "ON"}

    def requirements(self):
        self.requires("core-types/1.4.6@vrte-ci-prj4/testing")
        self.requires("exm-executionclient-lib/5.0.11-rc.1@vrte-ci-prj4/testing")
        self.requires("safe-json-parser-lib/2.2.6@vrte-ci-prj4/testing")
        self.requires("tsync-ptp-lib/1.1.10@vrte-ci-prj4/testing")
        self.requires("flatcfg-lib/4.0.4@vrte-ci-prj4/testing")

    def build_requirements(self):
        self.build_requires(
            f"googletest-vrte/1.12.3@vrte-ci-prj4/testing", force_host_context=True
        )
        self.build_requires(
            f"flatbuffers/4.0.3@vrte-ci-prj4/testing", force_host_context=True
        )

    def build(self):
        super().build(
            {
                "WITH_TSYNC_DAEMON": self.options.WITH_TSYNC_DAEMON,
                # WITH_TSYNC_LIB is to ON for development reasons. The tsync-lib will be excluded from the package (see package function).
                "WITH_TSYNC_LIB": environ.get("WITH_TSYNC_LIB", default="ON"),
                "DO_COVERAGE": environ.get("DO_COVERAGE", default="ON"),
                "TREAT_WARNINGS_AS_ERRORS": environ.get(
                    "TREAT_WARNINGS_AS_ERRORS", default="ON"
                ),
            }
        )

    def package(self):
        self.copy("*", src=self._bin_dir, excludes=("lib", "include"))
        self.copy(
            pattern=f"deployment-ruleset-{self.name}.yaml",
            dst="integration",
            src="integration",
            keep_path=False,
        )

    def package_info(self):
        super().package_info()
        dsl_dir = Path(self.package_folder) / "studioartifacts" / "dsls"
        self.user_info.dsls = [str(dsl) for dsl in dsl_dir.glob("*.ecucfgdsl")]
