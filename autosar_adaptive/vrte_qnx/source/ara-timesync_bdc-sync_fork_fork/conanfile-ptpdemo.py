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
from conans import ConanFile

CONAN_USER = "vrte-ci-prj10"

class TsyncPtpDemoConan(ConanFile):
    name = "tsync-ptp-demo"
    description = "AUTOSAR Adaptive Platform Time Synchronization - Demo Application."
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
        "WITH_TSYNC_PTP_DEMO": ["ON", "OFF"],
        "safety": [True, False]
    }
    default_options = {
        "WITH_TSYNC_PTP_DEMO": "ON",
        "safety": False
    }

    def config_options(self):
        if self.settings.os == "Linux":
            del self.options.safety

    def requirements(self):
        self.requires(f"core-types/4.1.6@{CONAN_USER}/stable")
        self.requires(f"exm-executionclient-lib/8.2.2@{CONAN_USER}/stable")
        self.requires(f"tsync-ptp-lib/6.0.3@{CONAN_USER}/stable")
        self.requires(f"flatcfg-lib/5.3.1@{CONAN_USER}/stable")

    def build_requirements(self):
        self.build_requires(
            f"googletest-vrte/1.12.8@{CONAN_USER}/stable", force_host_context=True)
        self.build_requires(
            f"flatbuffers/4.2.1@{CONAN_USER}/stable", force_host_context=True)
        self.build_requires(
            f"vrte_fs_processor_cli/10.18.5@vrte-ci/stable"
        )

    def build(self):
        super().build({
            "WITH_TSYNC_PTP_DEMO": self.options.WITH_TSYNC_PTP_DEMO})
