#
# Copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
#

from conans import ConanFile, CMake
import os
import sys
import shutil
from six import StringIO
sys.path.append(os.path.dirname(os.path.dirname(os.path.dirname(__file__))))
from conanfile_someip_base import DsomeipBaseConan

CONAN_USER = 'vrte-ci' # as per story 33299 there should be more than 5 lines after this to avoid collisions







class DsomeipUnitTestConan(DsomeipBaseConan):
    name = "dsomeip-ut"
    description = "Unit tests for dsomeip"
    license = "scancode-proprietary-license"
    url = "https://dev.azure.com/bosch-denso-common/VRTE-Communication/_git/dsomeip"

    # Settings must relate to ~/.conan/settings.yml and be a subset, are parameterized by the profile
    settings = "os", "arch", "compiler"
    # generators maintained in base class

    # Add vrte base logic
    python_requires = DsomeipBaseConan.python_requires
    python_requires_extend = DsomeipBaseConan.python_requires_extend

    options = {
        'coverage': ['ON', 'OFF']
    }
    default_options = {
        'coverage': 'ON'
    }

    def requirements(self):
        for requirement in self.vrte_ut_requirements:
            self.requires(requirement)

    def build_requirements(self):
        self.vrte_ut_build_requirements()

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

        # Do setup steps for UTs.
        variant_id = os.environ['VARIANT_ID']
        domain = os.environ['DOMAIN']
        VariantDataPackageName = os.environ['VARIANTDATAPACKAGENAME']

        # allochook_ut only enabled for QNX so far.
        if domain == 'VRTEonQNX':
            cmake.build(target='allochook_ut')
        cmake.build(target='ut')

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

