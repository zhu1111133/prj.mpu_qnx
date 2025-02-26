# ===========================================================================================
#  C O P Y R I G H T
# -------------------------------------------------------------------------------------------
# (c) [2024] by ETAS GmbH and DENSO CORPORATION. All rights reserved.
#
#  This file is property of Robert Bosch GmbH and ETAS GmbH. Any unauthorized copy, use or
#  distribution is an offensive act against international law and may be
#  prosecuted under federal law. Its content is company confidential.
# ===========================================================================================

from os import environ
from conans import CMake, ConanFile
import configparser

from conans import ConanFile, tools
from conans import CMake, ConanFile
from os import environ
import os
from pathlib import Path
import configparser
import ast
import shutil


CONAN_USER = "vrte-ci"

class LogFrameworkUnitTests(ConanFile):
    name = "log-framework-ut"
    description = "Self contained unit-test conan recipe for the LOG xAAP AUTOSAR Adaptive Platform"
    license = "scancode-proprietary-license"
    url = "https://bosch-denso-common@dev.azure.com/bosch-denso-common/VRTE-DevelopmentSupport/_git/dev-aap-ara-log"
    revision = "auto"
    author = "FUN"

    # Settings must relate to ~/.conan/settings.yml and be a subset, are parameterized by the profile
    settings = "os", "arch", "compiler"
    # generators maintained in base class

    # Add vrte base logic
    python_requires = f"vrte-conan-base/1.8.1@{CONAN_USER}/stable"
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
        # log-ecucfg-adaptor is required for the LOG ecucfg DSL files, to generate the test flatbuffers bin files
        self.build_requires(
            f"log-ecucfg-adaptor/4.1.15@vrte-ci-prj10/stable", force_host_context=True
        )
        self.build_requires(
            f"core-types/4.1.6@vrte-ci-prj10/stable", force_host_context=True
        )
        self.build_requires(
            f"exm-executionclient-lib/8.2.2@vrte-ci-prj10/stable", force_host_context=True
        )
        self.build_requires(
            f"flatcfg-lib/5.3.1@vrte-ci-prj10/stable", force_host_context=True
        )
        self.build_requires(
            f"log-dlt-lib/5.0.20@vrte-ci-prj10/stable", force_host_context=True
        )
        self.build_requires(
            f"googletest-vrte/1.12.8@vrte-ci-prj10/stable", force_host_context=True
        )
        self.build_requires(
            f"flatbuffers/4.2.1@vrte-ci-prj10/stable", force_host_context=True
        )
        self.build_requires(
            f"vrte_fs_processor_cli/10.18.5@{CONAN_USER}/stable"
        )
        self.build_requires(
            f"gitversion-dotnet/[^5.0.0]@{CONAN_USER}/stable"
        )
        self.build_requires(
            f"ctc/1.0.4@vrte-ci-prj10/stable", force_host_context=True
        )

    def build(self):
        conanbuildinfo = configparser.ConfigParser(allow_no_value=True),
        definitions = {
            "ARA_VERSION": self.options.ARA_VERSION,
            "TREAT_WARNINGS_AS_ERRORS": "ON",
            "INSTALL_CORE": "ON",
            "INSTALL_IF": "ON",
            "DLT_USER_IPC_PATH": "/tmp",
            "ARA_ENABLE_TESTS": "ON",
            "ENABLE_UT": "ON",
            "DO_COVERAGE": environ.get("DO_COVERAGE", default="ON"),
            "ADDRESS_SANITIZER": environ.get('ADDRESS_SANITIZER', default="OFF"),
            "THREAD_SANITIZER": environ.get('THREAD_SANITIZER', default="OFF"),
            "LEAK_SANITIZER": environ.get('LEAK_SANITIZER', default="OFF"),
            "UNDEFINED_SANITIZER": environ.get('UNDEFINED_SANITIZER', default="OFF"),
            "ENABLE_BT_HEAP_TRACER": environ.get('LOG_ENABLE_BT_HEAP_TRACER', default="OFF"),
        }
        cmake = CMake(self)
        cmake.verbose = True
        cmake.configure(
            source_folder="../../", build_folder=self._build_dir, defs=definitions
        )
        cmake.build()
        cmake.install()

# The test conan recipe does not require a package() function