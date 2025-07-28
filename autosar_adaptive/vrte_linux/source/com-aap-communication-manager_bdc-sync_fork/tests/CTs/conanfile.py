import os
import sys
sys.path.append(os.path.dirname(os.path.dirname(os.path.dirname(__file__))))
from conanfile_base import ComCommunicationManagerBase

CONAN_USER="vrte-ci"






class ComCommunicationManagerComponentTestConan(ComCommunicationManagerBase):
    name = "com-aap-communication-manager-ct"
    description = "<Dummy>"
    license = "<Dummy>"
    url = "https://dev.azure.com/bosch-denso-common/VRTE-Communication/_git/com-aap-communication-manager"

    # Settings must relate to ~/.conan/settings.yml and be a subset, are parameterized by the profile
    settings = "os", "arch", "compiler"
    # generators maintained in base class

    # Add vrte base logic
    python_requires = f"vrte-conan-base/1.2.0@{CONAN_USER}/tools"
    python_requires_extend = "vrte-conan-base.VRTEBase"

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
        self.run(f'{sys.executable} -u tests/CTs/scripts/ct_setup.py -v {variant_id} -d {domain} -p {VariantDataPackageName} --debug')

    def package(self):
        """ Package all CT artifacts. """
        self.copy(os.path.join("_ct", "*"), src=".")
        self.copy(os.path.join("pytest_ct.ini"), src=".")
