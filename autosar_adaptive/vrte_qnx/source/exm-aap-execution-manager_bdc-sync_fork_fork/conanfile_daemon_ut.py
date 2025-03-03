"""Unit test conanfile."""
#
# Copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
#
from conans import ConanFile, CMake
import os
from os import environ
import sys
from six import StringIO
import conanfile_constants
from conans import ConanFile, CMake  # pylint: disable=import-error
# from conan_settings import Blueprint


class ExmAapExecutionManagerConan(ConanFile):
    name = "exm-execution-manager.unittest"
    description = "Compiles the Unit tests from the ExecutionManagement"
    license = conanfile_constants.LICENSE
    url = conanfile_constants.URL
    revision = conanfile_constants.REVISION
    author = conanfile_constants.AUTHOR

    exports = "conanfile_constants.py"

    # Settings must relate to ~/.conan/settings.yml and be a subset, are parameterized by the profile
    settings = conanfile_constants.SETTINGS
    # generators maintained in base class

    # Add vrte base logic
    python_requires = conanfile_constants.PYTHON_REQUIRES
    python_requires_extend = conanfile_constants.PYTHON_REQUIRES_EXTEND

    options = conanfile_constants.OPTIONS

    default_options = {
        "ARA_VERSION" : "ar-21-11",
        "LOGGER_TYPE": 'ARALOG',
        "EXM_BUILD_SCOPE" : "daemon",
        "CONFIG_TYPE" : "FLATBUFFER",
        "safety": False
    }

    def config_options(self):
        if self.settings.os == "Linux":
            del self.options.safety

    def requirements(self):
        # Build order level 1
        self.requires(conanfile_constants.core_types)
        self.requires(conanfile_constants.safe_json_parser)
        self.requires(conanfile_constants.pipc)
        # Build order level 2
        self.requires(conanfile_constants.flatcfg_lib)
        self.requires(conanfile_constants.ucms_ipc)
        # Build order level 5
        self.requires(conanfile_constants.log_framework_if)
        self.requires(conanfile_constants.ctc)
        # Build order level 6
        self.requires(conanfile_constants.phm_lib)

    def build_requirements(self):
        self.build_requires(conanfile_constants.googletest_vrte, force_host_context=True)
        self.build_requires(conanfile_constants.flatbuffers, force_host_context=True)
        self.build_requires(conanfile_constants.log_cfg_adaptor, force_host_context=True)

    def _configure_cmake(self, definitions:dict={}):
        cmake = CMake(self)
        cmake.definitions.update(definitions)
        cmake.verbose = True
        cmake.configure(source_folder=".", build_folder=self._build_dir)
        return cmake

    def build(self):

        """CMake build the package."""
        # CTC is supported only for QNX x86_64
        if self.settings.os == "Neutrino" and self.settings.arch == "x86_64":  # pylint: disable=no-member
            coverage = "ctc"
        else:
            coverage = "none"

        cmake = CMake(self)
        cmake = self._configure_cmake(definitions={"DO_COVERAGE": environ.get('DO_COVERAGE', default="ON"),
                                                   "ARA_VERSION": self.options.ARA_VERSION,
                                                   "EXM_BUILD_SCOPE": self.options.EXM_BUILD_SCOPE,
                                                   "BUILD_UT" : "TRUE"})
        cmake.build(target="VRTE_UT")

    def package(self):
        """Package all artifacts."""
        # package the _ut folder content
        self.copy(os.path.join("_ut", "*"), src=".")
