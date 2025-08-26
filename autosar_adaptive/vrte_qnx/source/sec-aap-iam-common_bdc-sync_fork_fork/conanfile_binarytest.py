import os
from conan_settings import ConanIAMSettings
from conans import ConanFile  # pylint: disable=import-error


class ConanIAMBinaryTest(ConanFile):
    name = ConanIAMSettings.name + ".bintest"
    description = "Qualification tests package for " + ConanIAMSettings.name

    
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
        "ENABLE_UT": False,
        "ENABLE_BT": True,
        "ENABLE_CT": False,
    }

    def config_options(self):
        if self.settings.os == "Linux":
            del self.options.safety
            
    def build(self):
        super().build(definitions=ConanIAMBinaryTest.build_definitions)

    def requirements(self):
        """Load requirements."""
        for requiredpackage in ConanIAMSettings.binarytest_requirements:
            self.requires(requiredpackage)

    def build_requirements(self):
        """Load build requirements."""
        for requiredbuild in ConanIAMSettings.binarytest_build_requirement:
            self.build_requires(requiredbuild, force_host_context=True)

    def package(self):
        """Package all BT artifacts."""
        self.copy(os.path.join('_bt', '*'), src='.')
        self.copy(os.path.join('pytest_bt.ini'), src='.')
        self.copy(os.path.join('traceability/'), src='.')
        self.copy(pattern=f"deployment-ruleset-iam-common.bintest.yaml", dst="integration", src="integration", keep_path=False)

    # def package_info(self):
