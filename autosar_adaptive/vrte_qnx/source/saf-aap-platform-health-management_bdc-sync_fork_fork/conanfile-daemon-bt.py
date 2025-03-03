import os
from conanfile_phm_base import PhmBaseConan

class PhmSoftwareBinaryTestConan(PhmBaseConan):
    name = "phm-daemon-bt"
    description = "Phm binary tests"
    license = "scancode-proprietary-license"
    url = "https://bosch-denso-common@dev.azure.com/bosch-denso-common/VRTE-Safety/_git/saf-aap-platform-health-management"
    revision = "auto"
    author = "VRTESafetyTeam"

    def requirements(self):
        for requiredpackage in self.binarytest_requirements:
            self.requires(requiredpackage)

    def build_requirements(self):
        """Build requirements."""
        for requiredpackage, host_context_value in self.build_ct_bt_test_requirements.items():
            self.build_requires(requiredpackage, force_host_context=host_context_value)

    def build(self):
        # Build all binaries required for testing
        super().build(definitions={
            "BUILD_PACKAGE_TEST_BT": "ON",
            "TEST_BT_HEAP_VERIFICATION": "OFF",  # WARNING: This must be OFF for develop-vrte and main builds. 
            "ARA_VERSION": self.options.ARA_VERSION,
            "BUILD_PACKAGE_LIB": "ON",          # Build required till test stage can fetch from phm-lib pipeline
            "BUILD_PACKAGE_RECOVERY_LIB": "ON", # Build required till test stage can fetch from phm-recovery-lib pipeline
        })

    def package(self):
        """ Package all BT artifacts. """
        self.copy(os.path.join("pytest_bt.ini"), src=".")
        self.copy(os.path.join("_bt", "*"), src=".")
        self.copy(os.path.join("_test_reports", "_bt_reports", "*"), src=".")
        self.copy(os.path.join("tools", "*"), src=".")
        self.copy(os.path.join( "requirements.txt"), src=".")

