# ============================================================================
#  C O P Y R I G H T
# ----------------------------------------------------------------------------
#  Copyright (c) 2021-2022 by Robert Bosch GmbH. All rights reserved.
#
#  This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
#  distribution is an offensive act against international law and may be
#  prosecuted under federal law. Its content is company confidential.
# ============================================================================

from conans import ConanFile

from conans import CMake, ConanFile

CONAN_USER = "vrte-ci"

class LogFrameworkDev(ConanFile):
    name = "log-framework-dev"
    description = "Logging for the ARA Platform - development enabler conan recipe"
    license = "Proprietary"
    url = "https://bosch-denso-common@dev.azure.com/bosch-denso-common/VRTE-DevelopmentSupport/_git/dev-aap-ara-log"

    # Settings must relate to ~/.conan/settings.yml and be a subset, are parameterized by the profile
    settings = "os", "arch", "compiler"
    # generators maintained in base class

    # Add vrte base logic
    python_requires = f"vrte-conan-base/1.2.0@{CONAN_USER}/tools"
    python_requires_extend = "vrte-conan-base.VRTEBase"

    def requirements(self):
        self.requires("core-types/1.4.6@vrte-ci-prj4/stable")
        self.requires("log-dlt-lib/4.0.8-rc.1@vrte-ci-prj4/prerelease")
        self.requires("exm-executionclient-lib/5.0.11-rc.1@vrte-ci-prj4/prerelease")
        self.requires("flatcfg-lib/4.0.4@vrte-ci-prj4/stable")
        self.requires("log-ecucfg-adaptor/3.0.6@vrte-ci-prj4/stable")

    def build_requirements(self):
        self.build_requires(
            "googletest-vrte/1.12.3@vrte-ci-prj4/stable", force_host_context=True
        )
        self.build_requires(
            "flatbuffers/4.0.3@vrte-ci-prj4/stable", force_host_context=True
        )

    def build(self):
        definitions = {
            "ARA_VERSION": "ar-21-11",
            "DO_COVERAGE": "OFF",
            "ARA_ENABLE_TESTS": "ON",
            "INSTALL_CORE": "ON",
            "INSTALL_IF": "ON",
            "DLT_USER_IPC_PATH": "/tmp",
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
