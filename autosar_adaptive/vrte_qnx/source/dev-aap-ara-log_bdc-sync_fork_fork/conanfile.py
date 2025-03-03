# ==============================================================================================
#  C O P Y R I G H T
# ----------------------------------------------------------------------------------------------
# (c) [2021-2024] by Robert Bosch GmbH and ETAS GmbH and DENSO CORPORATION. All rights reserved.
#
#  This file is property of Robert Bosch GmbH and ETAS GmbH. Any unauthorized copy, use or
#  distribution is an offensive act against international law and may be
#  prosecuted under federal law. Its content is company confidential.
# ==============================================================================================

from os import environ

from conans import CMake, ConanFile

CONAN_USER = "vrte-ci"

class LogFrameworkDev(ConanFile):
    name = "log-framework-dev"
    description = "LOG Library implementation for the xAAP AUTOSAR Adaptive Platform - dev-enabler conan recipe"
    license = "scancode-proprietary-license"
    url = "https://bosch-denso-common@dev.azure.com/bosch-denso-common/VRTE-DevelopmentSupport/_git/dev-aap-ara-log"
    revision = "auto"
    author = "FUN"

    # Settings must relate to ~/.conan/settings.yml and be a subset, are parameterized by the profile
    settings = "os", "arch", "compiler"
    # generators maintained in base class

    # Add vrte base logic
    python_requires = f"vrte-conan-base/1.8.1@vrte-ci/stable"
    python_requires_extend = "vrte-conan-base.VRTEBase"

    def requirements(self):
        self.requires(f"core-types/4.1.6@vrte-ci-prj10/stable")
        self.requires(f"exm-executionclient-lib/8.2.2@vrte-ci-prj10/stable")
        self.requires(f"flatcfg-lib/5.3.1@vrte-ci-prj10/stable")
        self.requires(f"log-dlt-lib/5.0.20@vrte-ci-prj10/stable")

    def build_requirements(self):
        self.build_requires(
            f"googletest-vrte/1.12.8@vrte-ci-prj10/stable", force_host_context=True
        )
        self.build_requires(
            "flatbuffers/4.2.1@vrte-ci-prj10/stable", force_host_context=True
        )
        self.build_requires(
            f"ctc/1.0.4@vrte-ci-prj10/stable", force_host_context=True
        )
        self.build_requires(
            f"vrte_fs_processor_cli/10.18.5@vrte-ci/stable"
        )
        self.build_requires(
            f"gitversion-dotnet/[^5.0.0]@vrte-ci/stable"
        )

    def build(self):
        definitions = {
            "ARA_VERSION": "ar-21-11",
            "TREAT_WARNINGS_AS_ERRORS": "ON",
            "INSTALL_CORE": "ON",
            "INSTALL_IF": "ON",
            "DLT_USER_IPC_PATH": "/tmp",
            "ARA_ENABLE_TESTS": "OFF",
            "ENABLE_UT": "OFF",
            "DO_COVERAGE": "OFF",
            "ENABLE_CT": "OFF",
            "ENABLE_BT": "OFF",
            "ADDRESS_SANITIZER": environ.get('ADDRESS_SANITIZER', default="OFF"),
            "THREAD_SANITIZER": environ.get('THREAD_SANITIZER', default="OFF"),
            "LEAK_SANITIZER": environ.get('LEAK_SANITIZER', default="OFF"),
            "UNDEFINED_SANITIZER": environ.get('UNDEFINED_SANITIZER', default="OFF"),
            "ENABLE_BT_HEAP_TRACER": environ.get('LOG_ENABLE_BT_HEAP_TRACER', default="ON"),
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
