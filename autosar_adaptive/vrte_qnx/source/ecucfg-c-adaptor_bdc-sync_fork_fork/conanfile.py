# ======================================================================================================
#  C O P Y R I G H T
# ------------------------------------------------------------------------------------------------------
#  Copyright (c) 2021-2024 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
#
#  This file is property of Robert Bosch GmbH and ETAS GmbH. Any unauthorized copy, use or
#  distribution is an offensive act against international law and may be
#  prosecuted under federal law. Its content is company confidential.
# ======================================================================================================

from os import environ
from pathlib import Path

from conans import ConanFile, tools

CONAN_USER = "vrte-ci-prj10"

class LogCfgAdaptorConan(ConanFile):
    name = "log-ecucfg-adaptor"
    description = (
        "Adaptor module for flatcfg, providing C wrapper APIs used in DLT Daemon"
    )
    license = "scancode-proprietary-license"
    url = "https://dev.azure.com/bosch-denso-common/VRTE-DevelopmentSupport/_git/ecucfg-c-adaptor"

    # Settings must relate to ~/.conan/settings.yml and be a subset,
    # are parameterized by the profile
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
        self.requires(f"core-types/4.1.6@vrte-ci-prj10/stable")
        self.requires(f"flatcfg-lib/5.3.1@vrte-ci-prj10/stable")
        self.requires(f"vrte_fs_processor_cli/10.18.5@vrte-ci/stable")

    def build_requirements(self):
        self.build_requires(
            f"googletest-vrte/1.12.8@vrte-ci-prj10/stable", force_host_context=True
        )
        self.build_requires(
            "flatbuffers/4.2.1@vrte-ci-prj10/stable", force_host_context=True
        )
        self.build_requires(
            f"vrte_fs_processor_cli/10.18.5@vrte-ci/stable"
        )
        self.build_requires(
            f"ctc/1.0.4@vrte-ci-prj10/stable", force_host_context=True
        )

    def build(self):
        super().build(
            {
                "DO_COVERAGE": environ.get("DO_COVERAGE", default="ON"),
                "TREAT_WARNINGS_AS_ERRORS": environ.get('TREAT_WARNINGS_AS_ERRORS', default="ON"),
            }
        )

    def package(self):
        """ Conan package method. """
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

    def source(self):
        git = tools.Git()
        git.clone(self.url)
