# ============================================================================
#  C O P Y R I G H T
# ----------------------------------------------------------------------------
#  Copyright (c) 2021-2022 by Robert Bosch GmbH. All rights reserved.
#
#  This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
#  distribution is an offensive act against international law and may be
#  prosecuted under federal law. Its content is company confidential.
# ============================================================================

from os import environ
from conans import ConanFile

CONAN_USER = "vrte-ci"

class TsyncPtpDemoConan(ConanFile):
    name = "e2e-test"
    description = "Adaptive Platform Time Synchronisation - End to End testing"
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

    options = {
        "WITH_E2E_TEST_APP": ["ON", "OFF"],
    }
    default_options = {
        "WITH_E2E_TEST_APP": "ON",
    }

    def requirements(self):
        self.requires(f"core-types/1.4.6@vrte-ci-prj4/stable")
        self.requires(f"exm-executionclient-lib/5.0.11-rc.1@vrte-ci-prj4/stable")
        self.requires(f"safe-json-parser-lib/2.2.6@vrte-ci-prj4/stable")
        self.requires(f"tsync-ptp-lib/1.1.10@vrte-ci-prj4/stable")
        self.requires(f"tsync-ptp-daemon/1.1.8@vrte-ci-prj4/stable")
        self.requires(f"flatcfg-lib/4.0.4@vrte-ci-prj4/stable")

    def build_requirements(self):
        self.build_requires(
            f"googletest-vrte/1.12.3@vrte-ci-prj4/stable", force_host_context=True)
        self.build_requires(
            f"flatbuffers/4.0.3@vrte-ci-prj4/stable", force_host_context=True)

    def build(self):
        super().build({
            "WITH_E2E_TEST_APP": self.options.WITH_E2E_TEST_APP,
            "WITH_TSYNC_DAEMON": environ.get('WITH_TSYNC_DAEMON', default="ON"),
            # WITH_TSYNC_LIB is to ON for development reasons. The tsync-lib will be excluded from the package (see package function).
            "WITH_TSYNC_LIB": environ.get('WITH_TSYNC_LIB', default="ON"),
            "DO_COVERAGE": environ.get('DO_COVERAGE', default="OFF"),
            "WITH_TSYNC_UT": environ.get('WITH_TSYNC_UT', default="OFF"),
            "WITH_TSYNC_QT": environ.get('WITH_TSYNC_UT', default="OFF"),
            "TREAT_WARNINGS_AS_ERRORS": environ.get('TREAT_WARNINGS_AS_ERRORS', default="ON")})
