import os
from conanfile_phm_base import PhmBaseConan

class PhmSoftwareUnitTestConan(PhmBaseConan):
    name = "phm-daemon-ut"
    description = "Phm Unit Tests"
    license = "scancode-proprietary-license"
    url = "https://bosch-denso-common@dev.azure.com/bosch-denso-common/VRTE-Safety/_git/saf-aap-platform-health-management"
    revision = "auto"
    author = "VRTESafetyTeam"

    def requirements(self):
        for requiredpackage in self.unittest_requirements:
            self.requires(requiredpackage)
    
    def build_requirements(self):
        """Build requirements."""
        for requiredpackage, host_context_value in self.build_ut_test_requirements.items():
            self.build_requires(requiredpackage, force_host_context=host_context_value)

    def build(self):
        # Build all binaries required for testing
        super().build(definitions={
            "BUILD_PACKAGE_TEST_UT": "ON",
            "ARA_VERSION": self.options.ARA_VERSION,
        })

    def package(self):
        """ Package all artifacts. """
        self.copy(os.path.join("pytest_ut.ini"), src=".")
        self.copy(os.path.join("_ut", "*"), src=".")
        self.copy(os.path.join("_test_reports", "_ut_reports", "*"), src=".")
        self.copy(os.path.join("tools", "*"), src=".")
        self.copy(os.path.join( "requirements.txt"), src=".")
