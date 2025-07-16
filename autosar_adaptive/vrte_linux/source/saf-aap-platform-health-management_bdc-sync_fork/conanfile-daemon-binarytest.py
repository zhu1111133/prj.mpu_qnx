import os
import sys
from conanfile_phm_constants import PhmBaseConan

class PhmSoftwareBinaryTestConan(PhmBaseConan):
    name = "phm-daemon-binarytest"
    description = "Phm binary tests"
    license = "proprietary"
    url = "https://bosch-denso-common@dev.azure.com/bosch-denso-common/VRTE-Safety/_git/saf-aap-platform-health-management"
    revision = "auto"
    author = "VRTESafetyTeam"

    def requirements(self):
        for requiredpackage in self.binarytest_requirements:
            self.requires(requiredpackage)

    def build(self):
        # Build all binaries required for testing
        super().build(definitions={
            "BUILD_PACKAGE_TEST_BT": "ON",
            "ARA_VERSION": self.options.ARA_VERSION,
            "BUILD_PACKAGE_LIB": "ON",          # Build required till test stage can fetch from phm-lib pipeline
            "BUILD_PACKAGE_RECOVERY_LIB": "ON", # Build required till test stage can fetch from phm-recovery-lib pipeline
        })

        # Create image for testing
        variant_id = os.environ['VARIANT_ID']
        domain = os.environ['DOMAIN']
        VariantDataPackageName = os.environ['VARIANTDATAPACKAGENAME']
        print(f'running VRTE_BT setup_image.py with {sys.executable} for variant {variant_id} and domain {domain} with profiles {VariantDataPackageName}')
        # usage of sys.executable instead of python3 is required here to make sure the proper python is used
        # some packages (e.g. yocto-sdk) introduce an own python that is used due to the activate.sh script and
        # is then missing the pip packages or having the wrong version
        # using sys.executable the same binary is used for subprocess calls as this script was called
        self.run(f'{sys.executable} -u tests/VRTE_BT/scripts/setup_image.py -v {variant_id} -d {domain} -p {VariantDataPackageName} --debug')

    def package(self):
        """ Package all BT artifacts. """
        self.copy(os.path.join("pytest_bt.ini"), src=".")
        self.copy(os.path.join("_bt", "*"), src=".")
        self.copy(os.path.join("_test_reports", "_bt_reports", "*"), src=".")
        self.copy(os.path.join("tools", "*"), src=".")
        self.copy(os.path.join( "requirements.txt"), src=".")
