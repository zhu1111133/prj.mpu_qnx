import os
import sys

sys.path.append(os.path.dirname(os.path.dirname(os.path.dirname(__file__))))
from conanfile_base import ComCommunicationManagerBase

CONAN_USER="vrte-ci"






class ComSoftwareUnitTestConan(ComCommunicationManagerBase):
    name = "com-aap-communication-manager-ut"
    description = "<Dummy>"
    license = "<Dummy>"
    url = "https://bosch-denso-common@dev.azure.com/bosch-denso-common/VRTE-Communication/_git/com-aap-communication-manager"

    # Settings must relate to ~/.conan/settings.yml and be a subset, are parameterized by the profile
    settings = "os", "arch", "compiler"
    # generators maintained in base class

    # Add vrte base logic
    python_requires = f"vrte-conan-base/1.2.0@{CONAN_USER}/tools"
    python_requires_extend = "vrte-conan-base.VRTEBase"

    options = {}
    default_options = {}

    def imports(self):
        super().imports()

    # def _configure_cmake(self, definitions:dict={}):
    #     cmake = CMake(self)
    #     cmake.definitions.update(definitions)
    #     # Use the root folder as source folder
    #     cmake.configure(source_folder="../../", build_folder=self._build_dir)
    #     return cmake

    def build(self):
        # if self.settings.os == "Neutrino" and self.settings.arch == "x86_64": # CTC is supported only for QNX x86_64
        #     coverage = "ctc"
        # else:
        #     coverage = "none"
        # cmake = self._configure_cmake(definitions={"do_Coverage":coverage})
        # cmake.build(target='ut')

        # Do setup steps for UTs.
        variant_id = os.environ['VARIANT_ID']
        domain = os.environ['DOMAIN']
        VariantDataPackageName = os.environ['VARIANTDATAPACKAGENAME']
        print(
            f'running ut_setup.py with {sys.executable} for variant {variant_id} and domain {domain} with profiles {VariantDataPackageName}')
        # usage of sys.executable instead of python3 is required here to make sure the proper python is used
        # some packages (e.g. yocto-sdk) introduce an own python that is used due to the activate.sh script and
        # is then missing the pip packages or having the wrong version
        # using sys.executable the same binary is used for subprocess calls as this script was called
        self.run(f'{sys.executable} -u tests/UTs/scripts/ut_setup.py -v {variant_id} -d {domain} -p {VariantDataPackageName} --debug')

    def package(self):
        """ Package all artifacts. """
        self.copy(os.path.join("_ut", "*"), src=".")
        self.copy(os.path.join("_test_reports", "_ut_reports", "*"), src=".")
