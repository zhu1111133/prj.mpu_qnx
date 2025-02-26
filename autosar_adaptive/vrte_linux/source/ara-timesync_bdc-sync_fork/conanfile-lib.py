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
from pathlib import Path

CONAN_USER = "vrte-ci"

class TsyncLibConan(ConanFile):
    name = "tsync-lib"
    description = "Adaptive Platform Time Synchronisation - Library"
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

    options = {"WITH_TSYNC_LIB": ["ON", "OFF"]}
    default_options = {"WITH_TSYNC_LIB": "ON"}

    def requirements(self):
        self.requires(f"core-types/1.4.6@vrte-ci-prj4/testing")
        self.requires(f"exm-executionclient-lib/5.0.11-rc.1@vrte-ci-prj4/testing")
        self.requires(f"safe-json-parser-lib/2.2.6@vrte-ci-prj4/testing")
        self.requires(f"tsync-ptp-lib/1.1.10@vrte-ci-prj4/testing")
        self.requires(f"flatcfg-lib/4.0.4@vrte-ci-prj4/testing")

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
                "WITH_TSYNC_DAEMON": environ.get("WITH_TSYNC_DAEMON", default="OFF"),
                "WITH_TSYNC_LIB": self.options.WITH_TSYNC_LIB,
                "DO_COVERAGE": environ.get("DO_COVERAGE", default="ON"),
                "TREAT_WARNINGS_AS_ERRORS": environ.get(
                    "TREAT_WARNINGS_AS_ERRORS", default="ON"
                ),
            }
        )

    def package(self):
        """Conan package method."""
        super().package()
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
