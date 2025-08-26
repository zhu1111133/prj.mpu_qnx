from conans import ConanFile, CMake
import os
import sys


class PipcComponentTestConan(ConanFile):
    name = "pipc-ct"
    description = "<Dummy>"
    license = "<Dummy>"
    url = "https://dev.azure.com/bosch-denso-common/VRTE-Communication/_git/com-aap-communication-manager"

    # Settings must relate to ~/.conan/settings.yml and be a subset, are parameterized by the profile
    settings = "os", "arch", "compiler"

    options = {
        "coverage": ["ON", "OFF"],
        "dsomeip_tests": ["ON", "OFF"],
        "only_dsomeip_tests": ["ON", "OFF"],
        "testing_mode": ["vvc", "standalone"],
        "ARA_VERSION": ["ar-20-11", "ar-21-11"]
    }
    default_options = {
        "coverage": "ON",
        "dsomeip_tests": "OFF",
        "only_dsomeip_tests": "ON",
        "testing_mode": "vvc",
        "ARA_VERSION": "ar-21-11"
    }

    # generators maintained in base class

    # Add vrte base logic
    python_requires = "vrte-conan-base/1.2.0@vrte-ci/tools"
    python_requires_extend = "vrte-conan-base.VRTEBase"

    def build_requirements(self):
        self.build_requires("googletest-vrte/1.11-latest@vrte-ci/baselines", force_host_context=True)

    def imports(self):
        super().imports()

    def build(self):
        variant_id = os.environ['VARIANT_ID']
        domain = os.environ['DOMAIN']
        VariantDataPackageName = os.environ['VARIANTDATAPACKAGENAME']
        print(
            f'running ct_setup.py with {sys.executable} for variant {variant_id} and domain {domain} with profiles {VariantDataPackageName}')
        # usage of sys.executable instead of python3 is required here to make sure the proper python is used
        # some packages (e.g. yocto-sdk) introduce an own python that is used due to the activate.sh script and
        # is then missing the pip packages or having the wrong version
        # using sys.executable the same binary is used for subprocess calls as this script was called
        self.run(
            f'{sys.executable} -u tests/CTs/pytatoo/ct_setup.py -v {variant_id} -d {domain} -p {VariantDataPackageName} --debug')

    def package(self):
        """ Package all CT artifacts. """
        self.copy(os.path.join("_ct", "*"), src=".")
        self.copy(os.path.join("pytatoo_ct.ini"), src=".")
