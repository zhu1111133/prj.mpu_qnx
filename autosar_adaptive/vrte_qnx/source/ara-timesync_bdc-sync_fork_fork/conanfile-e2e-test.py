#!/usr/bin/env python3
# ============================================================================================
# C O P Y R I G H T
# --------------------------------------------------------------------------------------------
# (c) [2022-2024] Robert Bosch GmbH and ETAS GmbH and DENSO CORPORATION. All rights reserved.
#
# The reproduction, distribution and utilization of this file as
# well as the communication of its contents to others without express
# authorization is prohibited. Offenders will be held liable for the
# payment of damages. All rights reserved in the event of the grant
# of a patent, utility model or design.
# ============================================================================================

from os import environ
from conans import ConanFile

CONAN_USER = "vrte-ci"

class TsyncPtpDemoConan(ConanFile):
    name = "e2e-test"
    description = "AUTOSAR Adaptive Platform Time Synchronization - End-to-End (e2e) Test"
    license = "scancode-proprietary-license"
    url = "https://bosch-denso-common@dev.azure.com/bosch-denso-common/VRTE-TimeManagement/_git/ara-timesync"
    revision = "auto"
    author = "FUN"

    # Settings must relate to ~/.conan/settings.yml and be a subset, are parameterized by the profile
    settings = "os", "arch", "compiler"
    # generators maintained in base class

    # Add vrte base logic
    python_requires = f"vrte-conan-base/1.8.1@{CONAN_USER}/stable"
    python_requires_extend = "vrte-conan-base.VRTEBase"

    options = {
        "WITH_E2E_TEST_APP": ["ON", "OFF"],
        "safety": [True, False]
    }
    default_options = {
        "WITH_E2E_TEST_APP": "ON",
        "safety": False
    }

    def config_options(self):
        if self.settings.os == "Linux":
            del self.options.safety

    def requirements(self):
        self.requires(f"core-types/[^4.0.0]@{CONAN_USER}/stable")
        self.requires(f"exm-executionclient-lib/[^8.0.0]@{CONAN_USER}/stable")
        self.requires(f"flatcfg-lib/[^5.1.0]@{CONAN_USER}/stable")
        self.requires(f"tsync-ptp-daemon/[^1.0.0]@{CONAN_USER}/stable")
        
    def build_requirements(self):
        self.build_requires(
            f"googletest-vrte/[~1.12.0]@{CONAN_USER}/stable", force_host_context=True)
        self.build_requires(
            f"flatbuffers/[^4.0.0]@{CONAN_USER}/stable", force_host_context=True)
        self.build_requires(
            f"vrte_fs_processor_cli/[^10.0.0]@{CONAN_USER}/stable"
        )

    def build(self):
        super().build({
            "WITH_E2E_TEST_APP": self.options.WITH_E2E_TEST_APP,
            "WITH_TSYNC_DAEMON": environ.get('WITH_TSYNC_DAEMON', default="ON"),
            "WITH_TSYNC_DAEMON_TESTS": environ.get("WITH_TSYNC_DAEMON_TESTS", default="OFF"),
            "WITH_TSYNC_LIB": environ.get('WITH_TSYNC_LIB', default="ON"),
            "WITH_TSYNC_LIB_TESTS": environ.get('WITH_TSYNC_LIB_TESTS', default="OFF"),
            "WITH_TSYNC_PTP_LIB": environ.get("WITH_TSYNC_PTP_LIB", default="ON"),
            "WITH_TSYNC_PTP_LIB_TESTS": environ.get('WITH_TSYNC_PTP_LIB_TESTS', default="OFF"),
            "DO_COVERAGE": environ.get('DO_COVERAGE', default="OFF"),
            "WITH_TSYNC_UT": environ.get('WITH_TSYNC_UT', default="OFF"),
            "WITH_TSYNC_QT": environ.get('WITH_TSYNC_QT', default="OFF"),
            "TREAT_WARNINGS_AS_ERRORS": environ.get('TREAT_WARNINGS_AS_ERRORS', default="ON")})
