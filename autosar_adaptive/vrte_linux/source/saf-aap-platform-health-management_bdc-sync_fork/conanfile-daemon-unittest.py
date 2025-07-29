import os
import sys
from conanfile_phm_constants import PhmBaseConan

class PhmSoftwareUnitTestConan(PhmBaseConan):
    name = "phm-daemon-unittest"
    description = "Phm Unit Tests"
    license = "proprietary"
    url = "https://bosch-denso-common@dev.azure.com/bosch-denso-common/VRTE-Safety/_git/saf-aap-platform-health-management"
    revision = "auto"
    author = "VRTESafetyTeam"

    def requirements(self):
        for requiredpackage in self.unittest_requirements:
            self.requires(requiredpackage)

    def build(self):
        # Build all binaries required for testing
        super().build(definitions={
            "BUILD_PACKAGE_TEST_UT": "ON",
            "ARA_VERSION": self.options.ARA_VERSION,
        })

        # Create image for testing
        variant_id = os.environ['VARIANT_ID']
        domain = os.environ['DOMAIN']
        VariantDataPackageName = os.environ['VARIANTDATAPACKAGENAME']
        print(f'running setup_image.py with {sys.executable} for variant {variant_id} and domain {domain} with profiles {VariantDataPackageName}')
        # usage of sys.executable instead of python3 is required here to make sure the proper python is used
        # some packages (e.g. yocto-sdk) introduce an own python that is used due to the activate.sh script and
        # is then missing the pip packages or having the wrong version
        # using sys.executable the same binary is used for subprocess calls as this script was called
        self.run(f'{sys.executable} -u tests/VRTE_UT/scripts/setup_image.py -v {variant_id} -d {domain} -p {VariantDataPackageName} --debug')

    def package(self):
        """ Package all artifacts. """
        self.copy(os.path.join("pytest_ut.ini"), src=".")
        self.copy(os.path.join("_ut", "*"), src=".")
        self.copy(os.path.join("_test_reports", "_ut_reports", "*"), src=".")
        self.copy(os.path.join("tools", "*"), src=".")
        self.copy(os.path.join( "requirements.txt"), src=".")
