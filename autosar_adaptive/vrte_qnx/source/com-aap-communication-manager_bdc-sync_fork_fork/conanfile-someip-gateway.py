from conans import CMake, ConanFile, tools # pylint: disable=import-error
from conanfile_base_com import ComCommunicationManagerBase
import os


class ComCommunicationManagerConan(ComCommunicationManagerBase):
    name = "com-someip-gateway"
    description = "Package for the someip_domain_gateway"
    license = "scancode-proprietary-license"
    url = "https://bosch-denso-common@dev.azure.com/bosch-denso-common/VRTE-Communication/_git/com-aap-communication-manager"
    revision = "auto"
    author = "COM"

    def requirements(self):
        for requiredpackage in self.com_requirements:
            self.requires(requiredpackage)

    def source(self):
        super().source()
        git = tools.Git()
        git.checkout(self._vrte_branch, 'recursive')

    def build(self):
        cmake = CMake(self)
        cmake.configure(source_folder=".", build_folder=self._build_dir)
        self.run("cmake --build " + self._build_dir + " --target someip_domain_gateway")
        # Create empty _bin folder to satisfy the pipeline. We don't want to provide the gateway separately.
        self.run("mkdir -p _bin")

    def package(self):
        """ Package all artifacts. """
        # Copy SW binary stuff
        self.copy("*", src=self._bin_dir)
        # Copy test binaries for SYS.4 
        # temporary solution until Binary test package is introduced
        #self.copy(os.path.join("share", "tests","VRTE_BT", "IT_IPC","*"), src=self._bin_dir)
        
