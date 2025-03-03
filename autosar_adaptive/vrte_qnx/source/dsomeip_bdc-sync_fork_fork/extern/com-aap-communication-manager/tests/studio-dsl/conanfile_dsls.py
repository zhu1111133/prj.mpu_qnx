import sys, os
from conans import ConanFile, tools # pylint: disable=import-error
sys.path.append(os.path.dirname(os.path.dirname(os.path.dirname(__file__))))
from conanfile_base_com import ComCommunicationManagerBase

CONAN_USER="vrte-ci"

class ComCommunicationManagerDslsConan(ComCommunicationManagerBase):
    name = "com-communication-manager-dsls"
    description = "com-communication-manager-dsls"
    license = "Dummy"
    url = "https://bosch-denso-common@dev.azure.com/bosch-denso-common/VRTE-Communication/_git/com-aap-communication-manager"
    exports = "conanfile_dsls.py"
    python_requires = f"vrte-conan-base/1.8.1@{CONAN_USER}/stable"
    python_requires_extend = "vrte-conan-base.VRTEBase"

    def requirements(self):
        self.requires(self.package_version["vrte_fs_cli"])
    
    def source(self):
        super().source()
        git = tools.Git()
        git.checkout(self._vrte_branch, 'recursive')

    def build_requirements(self):
        pass

    def build(self):
        pass

    def package(self):
        pass

    def package_info(self):
        pass

    def generate(self):
        pass
