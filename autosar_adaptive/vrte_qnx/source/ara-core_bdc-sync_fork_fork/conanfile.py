#=========================================================================================================
# C O P Y R I G H T
#---------------------------------------------------------------------------------------------------------
# (c) [2021-2024] Robert Bosch GmbH and ETAS GmbH and DENSO CORPORATION. All rights reserved.
#
# The reproduction, distribution and utilization of this file as well as the communication of its contents
# to others without express authorization is prohibited. Offenders will be held liable for the payment of
# damages. All rights reserved in the event of the grant of a patent, utility model or design.
#=========================================================================================================

from os import environ
from conans import ConanFile, tools

CONAN_USER = "vrte-ci-prj10"

class CoreTypesConan(ConanFile):
    name = "core-types"
    description = "Platform Core-Types for the xAAP AUTOSAR Adaptive implementation"
    license = "scancode-proprietary-license"
    url = "https://bosch-denso-common@dev.azure.com/bosch-denso-common/VRTE-Central/_git/ara-core"
    revision = "auto"
    author = "FUN"

    # Settings must relate to ~/.conan/settings.yml and be a subset, are parameterized by the profile
    settings = "os", "arch", "compiler"
    # generators maintained in base class

    # Add vrte base logic
    python_requires = f"vrte-conan-base/2.0.0@vrte-ci/stable"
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

    def build_requirements(self):
        """ Conan build_requirements method. """
        self.build_requires(
            f"googletest-vrte/1.12.8@{CONAN_USER}/stable", force_host_context=True)
        self.build_requires(
            f"ctc/1.0.4@{CONAN_USER}/stable", force_host_context=True)

    def build(self):
        """ Conan build method. """
        # Uses VRTEBase.build
        super().build({
            # package options
            "ARA_VERSION": self.options.ARA_VERSION,
            # build options
            "ARA_CORE_BUILD_TESTING": environ.get('ARA_CORE_BUILD_TESTING', default="OFF"),
            "ARA_CORE_BUILD_SHARED_LIBS": environ.get("ARA_CORE_BUILD_SHARED_LIBS", default="ON"),
            "ARA_TEST_CTC_COVERAGE": environ.get('ARA_TEST_CTC_COVERAGE', default="ON"),
            "_ARA_CORE_BUILD_EXAMPLES": environ.get('_ARA_CORE_BUILD_EXAMPLES', default="OFF"),
            "_ARA_CORE_ADDRESS_SANITIZER": environ.get('_ARA_CORE_ADDRESS_SANITIZER', default="OFF"),
            "_ARA_CORE_LEAK_SANITIZER": environ.get('_ARA_CORE_LEAK_SANITIZER', default="OFF"),
            "_ARA_CORE_THREAD_SANITIZER": environ.get('_ARA_CORE_THREAD_SANITIZER', default="OFF"),
            "_ARA_CORE_UNDEFINED_SANITIZER": environ.get('_ARA_CORE_UNDEFINED_SANITIZER', default="OFF"),
            # Only enabled for the Native Linux build
            "_ARA_CORE_GCOV_INSTRUMENT": environ.get('_ARA_CORE_GCOV_INSTRUMENT', default="OFF")
        })

    def package(self):
        """ Conan package method. """
        # Copy over all files excluding /share and ALL.sym under tests/unit/coverage
        self.copy("*", src=self._bin_dir, excludes=("tests", "share"))

        # Copy over shared library files manually to deal with symlinks properly
        # Need to install non-symlink first so that symlinks have something to point to
        self.copy("*core-types.so.*.*", src=self._bin_dir)              # shared library
        self.copy("*core-types.so*", src=self._bin_dir, symlinks=True)  # shared library symlinks

        # Copy over deployment ruleset
        self.copy(pattern=f"deployment-ruleset-{self.name}.yaml",
                  dst="integration", src="integration", keep_path=False)

    def source(self):
        git = tools.Git()
        git.clone(self.url)
