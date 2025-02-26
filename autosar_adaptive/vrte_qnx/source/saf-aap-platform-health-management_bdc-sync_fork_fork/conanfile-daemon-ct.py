import os
from conanfile_phm_base import PhmBaseConan

class PhmSoftwareComponentTestConan(PhmBaseConan):
    name = "phm-daemon-ct"
    description = "Phm component tests"
    license = "scancode-proprietary-license"
    url = "https://bosch-denso-common@dev.azure.com/bosch-denso-common/VRTE-Safety/_git/saf-aap-platform-health-management"
    revision = "auto"
    author = "VRTESafetyTeam"

    def requirements(self):
        for requiredpackage in self.comptest_requirements:
            self.requires(requiredpackage)

    def build_requirements(self):
        """Build requirements."""
        for requiredpackage, host_context_value in self.build_ct_bt_test_requirements.items():
            self.build_requires(requiredpackage, force_host_context=host_context_value)

    def build(self):
        # Build all binaries required for testing
        super().build(definitions={
            "ARA_VERSION": self.options.ARA_VERSION,
            "BUILD_PACKAGE_TEST_CT": "ON",
        })

    def package(self):
        """ Package all artifacts. """
        self.copy(os.path.join("_ct", "*"), src=".")
        self.copy(os.path.join("_test_reports", "_ct_reports", "*"), src=".")
        self.copy(os.path.join( "requirements.txt"), src=".")
