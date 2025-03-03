# this class builds the unit test executables

import os
from conans import CMake, ConanFile  # pylint: disable=import-error
from conan_settings import ConanIAMSettings

from conans import ConanFile, CMake


class ConanIAMUnitTest(ConanFile):
    name = ConanIAMSettings.name + ".unittest"
    description = "Unit tests package for " + ConanIAMSettings.name
    license = ConanIAMSettings.LICENSE
    url = ConanIAMSettings.URL

    exports = "conan_settings.py"
    # Settings must relate to ~/.conan/settings.yml and be a subset, are parameterized by the profile
    settings = 'os', 'arch', 'compiler'
    # generators maintained in base class

    # Add vrte base logic
    python_requires = ConanIAMSettings.base_class
    python_requires_extend = 'vrte-conan-base.VRTEBase'

    options = ConanIAMSettings.options
    default_options = ConanIAMSettings.default_options

    build_definitions = {
        "ENABLE_TESTS": True,
        "ENABLE_UT": True,
        "ENABLE_CT": False,
        "ENABLE_BT": False,
        "DO_COVERAGE": True,
    }
        
    def config_options(self):
        if self.settings.os == "Linux":
            del self.options.safety
            
    def build(self):
       super().build(definitions=ConanIAMUnitTest.build_definitions)
       
    def requirements(self):
        """Load requirements."""
        for requiredpackage in ConanIAMSettings.unittest_requirements:
            self.requires(requiredpackage)

    def build_requirements(self):
        """Load build requirements."""
        for requiredbuild in ConanIAMSettings.unittest_build_requirement:
            self.build_requires(requiredbuild, force_host_context=True)
        self.requires(ConanIAMSettings.package_version["ctc"], force_host_context=True)      

    def package(self):
        """Package all artifacts."""
        # package the _ut folder content
        self.copy(os.path.join('_ut', '*'), src='.')
