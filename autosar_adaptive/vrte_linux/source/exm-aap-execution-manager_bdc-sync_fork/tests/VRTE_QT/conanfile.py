from conans import ConanFile, CMake
import os
import sys

class FcBlueprintBinaryTestConan(ConanFile):
    name = "test-automation-fc-blueprint-bt"
    description = "Binary test blue print"
    license = "proprietary"
    url = "https://dev.azure.com/bosch-denso-common/VRTE-Infrastructure/_git/test-automation-fc-blueprint"
    revision = "auto"
    author = "EXM"

    # Settings must relate to ~/.conan/settings.yml and be a subset, are parameterized by the profile
    settings = "os", "arch", "compiler"
    # generators maintained in base class

    # Add vrte base logic
    python_requires = "vrte-conan-base/1.0.0@vrte-ci/tools"
    python_requires_extend = "vrte-conan-base.VRTEBase"

    options = {}
    default_options = {}

    def requirements(self):
        version = self.get_dependency_version_from_branch()

    def build_requirements(self):
        version = self.get_dependency_version_from_branch()

    def imports(self):
        super().imports()

    def build(self):
        variant_id = os.environ['VARIANT_ID']
        domain = os.environ['DOMAIN']
        VariantDataPackageName = os.environ['VARIANTDATAPACKAGENAME']
        print(f'running bt_setup.py with {sys.executable} for variant {variant_id} and domain {domain} with profiles {VariantDataPackageName}')
        # usage of sys.executable instead of python3 is required here to make sure the proper python is used
        # some packages (e.g. yocto-sdk) introduce an own python that is used due to the activate.sh script and
        # is then missing the pip packages or having the wrong version
        # using sys.executable the same binary is used for subprocess calls as this script was called
        self.run(f'{sys.executable} -u tests/VRTE_QT/scripts/bt_setup.py -v {variant_id} -d {domain} -p {VariantDataPackageName} --debug')

    def package(self):
        """ Package all BT artifacts. """
        self.copy(os.path.join("_bt", "*"), src=".")
        self.copy(os.path.join("pytest_bt.ini"), src=".")
