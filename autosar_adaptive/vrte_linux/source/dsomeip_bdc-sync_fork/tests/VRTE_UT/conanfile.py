#
# Copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
#

from conans import ConanFile, CMake
import os
import sys
import shutil
from six import StringIO

CONAN_USER = 'vrte-ci' # as per story 33299 there should be more than 5 lines after this to avoid collisions







class DsomeipUnitTestConan(ConanFile):
    name = "dsomeip-ut"
    description = "<Dummy>"
    license = "<Dummy>"
    url = "https://dev.azure.com/bosch-denso-common/VRTE-Communication/_git/dsomeip"

    # Settings must relate to ~/.conan/settings.yml and be a subset, are parameterized by the profile
    settings = "os", "arch", "compiler"
    # generators maintained in base class

    # Add vrte base logic
    python_requires = f"vrte-conan-base/1.2.0@{CONAN_USER}/tools"
    python_requires_extend = "vrte-conan-base.VRTEBase"

    options = {
        'coverage': ['ON', 'OFF']
    }
    default_options = {
        'coverage': 'ON'
    }

    def requirements(self):
        self.requires(f"core-types/1.4.6@vrte-ci-prj4/stable")
        self.requires(f"log-framework-if/4.0.9-rc.1@vrte-ci-prj4/prerelease")
        self.requires(f"log-framework-core/4.0.9-rc.1@vrte-ci-prj4/prerelease")
        self.requires(f"safe-json-parser-lib/2.2.6@vrte-ci-prj4/stable")
        self.requires("exm-executionclient-lib/5.0.11-rc.1@vrte-ci-prj4/prerelease")
        self.requires("secoc-lib/5.1.0-rc.1@vrte-ci-prj4/prerelease")
        self.requires("flatcfg-lib/4.0.4@vrte-ci-prj4/stable")

    def build_requirements(self):
        self.build_requires(f"googletest-vrte/1.12.3@vrte-ci-prj4/stable", force_host_context=True)

    def _configure_cmake(self, definitions:dict={}):
        cmake = CMake(self)
        cmake.definitions.update(definitions)
        # Use the root folder as source folder
        cmake.configure(source_folder="../../", build_folder=self._build_dir)
        return cmake

    def build(self):
        if self.settings.os == "Neutrino" and \
           self.settings.arch == "x86_64" and \
           self.options.coverage == 'ON': # CTC is supported only for QNX x86_64 but can be user-disabled
            coverage = "ctc"
        else:
            coverage = "none"
        cmake = self._configure_cmake(
          definitions={
            "do_Coverage": coverage,
            "build_unit_tests": "ON"
          }
        )
        cmake.build(target='ut')

        # Do setup steps for UTs.
        variant_id = os.environ['VARIANT_ID']
        domain = os.environ['DOMAIN']
        VariantDataPackageName = os.environ['VARIANTDATAPACKAGENAME']
        print(f'running ut_setup.py with {sys.executable} for variant {variant_id} and domain {domain} with profiles {VariantDataPackageName}')
        # usage of sys.executable instead of python3 is required here to make sure the proper python is used
        # some packages (e.g. yocto-sdk) introduce an own python that is used due to the activate.sh script and
        # is then missing the pip packages or having the wrong version
        # using sys.executable the same binary is used for subprocess calls as this script was called
        ut_setup_out = StringIO()
        try:
            self.run(f'{sys.executable} -u tests/VRTE_UT/scripts/ut_setup.py -v {variant_id} -d {domain} -p {VariantDataPackageName} --debug', output=ut_setup_out)
        finally:
            self.output.warn(ut_setup_out.getvalue())

    def package(self):
        """ Package all artifacts. """
        # package the _ut folder content
        self.copy(os.path.join("_ut", "*"), src=".")

    def generate(self):
        """Generate additional files for the project."""
        # Poor man's toolchain generator for cmake: Copy the VRTE file to conan_toolchain.cmake
        shutil.copyfile(self.env["CONAN_CMAKE_TOOLCHAIN_FILE"], "conan_toolchain.cmake")

    def package_info(self):
        super().package_info()

