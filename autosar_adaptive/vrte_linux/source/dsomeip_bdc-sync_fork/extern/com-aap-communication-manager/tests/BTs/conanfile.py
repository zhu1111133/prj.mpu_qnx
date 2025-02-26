import os
import sys
sys.path.append(os.path.dirname(os.path.dirname(os.path.dirname(__file__))))
from conanfile_base import ComCommunicationManagerBase

class ComCommunicationManagerBinaryTestConan(ComCommunicationManagerBase):
    name = "com-aap-communication-manager-bt"
    description = "<Dummy>"
    license = "<Dummy>"
    url = "https://dev.azure.com/bosch-denso-common/VRTE-Communication/_git/com-aap-communication-manager"

    def requirements(self):
        for requiredpackage in self.commonbt_requirements:
            self.requires(requiredpackage)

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
        self.run(f'{sys.executable} -u tests/BTs/scripts/bt_setup.py -v {variant_id} -d {domain} -p {VariantDataPackageName} --debug')

    def package(self):
        """ Package all BT artifacts. """
        self.copy(os.path.join("_bt", "*"), src=".")
        self.copy(os.path.join("pytest_bt.ini"), src=".")
