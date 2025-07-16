# copyright 2022 Robert Bosch GmbH. All rights reserved.
from conans import ConanFile
import os
import sys


class SafeJsonParserBinaryTestsConan(ConanFile):
    name = "safe-json-bt"
    description = "Binary tests of package SafeJsonParser"
    license = "proprietary"
    author = "DATA"
    url = "https://bosch-denso-common@dev.azure.com/bosch-denso-common/VRTE-Central/_git/safe-json-parser"
    revision = "auto"

    # Settings must relate to ~/.conan/settings.yml and be a subset, are parameterized by the profile
    settings = "os", "arch", "compiler"
    # generators maintained in base class

    # Add vrte base logic
    python_requires = "vrte-conan-base/1.2.0@vrte-ci/tools"
    python_requires_extend = "vrte-conan-base.VRTEBase"

    def requirements(self):
        pass

    def build_requirements(self):
        self.build_requires(
            "googletest-vrte/1.12.3@vrte-ci-prj4/stable", force_host_context=True)

    def imports(self):
        super().imports()

    def build(self):
        variant_id = os.environ['VARIANT_ID']
        domain = os.environ['DOMAIN']
        VariantDataPackageName = os.environ['VARIANTDATAPACKAGENAME']
        print(
            f'running setup.py with {sys.executable} for variant {variant_id} and domain {domain} with profiles {VariantDataPackageName}')
        # usage of sys.executable instead of python3 is required here to make sure the proper python is used
        # some packages (e.g. yocto-sdk) introduce an own python that is used due to the activate.sh script and
        # is then missing the pip packages or having the wrong version
        # using sys.executable the same binary is used for subprocess calls as this script was called
        self.run(
            f'{sys.executable} -u tests/scripts/setup.py -v {variant_id} -d {domain} -p {VariantDataPackageName} --debug -t bt')

    def package(self):
        """ Package all BT artifacts. """
        self.copy(os.path.join("_bt", "*"), src=".")
