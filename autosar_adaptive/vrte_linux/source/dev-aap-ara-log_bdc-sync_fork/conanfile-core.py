# ============================================================================
#  C O P Y R I G H T
# ----------------------------------------------------------------------------
#  Copyright (c) 2021-2023 by Robert Bosch GmbH. All rights reserved.
#
#  This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
#  distribution is an offensive act against international law and may be
#  prosecuted under federal law. Its content is company confidential.
# ============================================================================

from os import environ

from conans import CMake, ConanFile

CONAN_USER = "vrte-ci"

class LogFrameworkCore(ConanFile):
    name = "log-framework-core"
    description = "Logging for the AUTOSAR Adaptive Platform - core library"
    license = "Proprietary"
    url = "https://bosch-denso-common@dev.azure.com/bosch-denso-common/VRTE-DevelopmentSupport/_git/dev-aap-ara-log"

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
        self.requires("core-types/1.4.6@vrte-ci-prj4/testing")
        self.requires("log-dlt-lib/4.0.8-rc.1@vrte-ci-prj4/testing")
        self.requires("exm-executionclient-lib/5.0.11-rc.1@vrte-ci-prj4/testing")
        self.requires("flatcfg-lib/4.0.4@vrte-ci-prj4/testing")
        self.requires("log-ecucfg-adaptor/3.0.6@vrte-ci-prj4/testing")
        self.requires("vrte_fs_processor_cli/[^8.0.0]@vrte-ci/stable")

    def build_requirements(self):
        self.build_requires(
            "googletest-vrte/1.12.3@vrte-ci-prj4/testing", force_host_context=True
        )
        self.build_requires(
            "flatbuffers/4.0.3@vrte-ci-prj4/testing", force_host_context=True
        )

    def build(self):
        definitions = {
            "ARA_ENABLE_TESTS": "ON",
            "ARA_VERSION": self.options.ARA_VERSION,
            "DLT_USER_IPC_PATH": "/tmp",
            "DO_COVERAGE": environ.get("DO_COVERAGE", default="ON"),
            "INSTALL_CORE": "ON",
            "INSTALL_IF": "OFF",
            "TREAT_WARNINGS_AS_ERRORS": "ON",
        }
        cmake = CMake(self)
        cmake.verbose = True
        cmake.configure(
            source_folder=".", build_folder=self._build_dir, defs=definitions
        )
        cmake.build()
        cmake.install()

    def package(self):
        """ Conan package method. """
        super().package()
        self.copy(
            pattern=f"deployment-ruleset-{self.name}.yaml",
            dst="integration",
            src="integration",
            keep_path=False,
        )
