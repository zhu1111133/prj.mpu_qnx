from conans import CMake, ConanFile, tools # pylint: disable=import-error
from conanfile_base_com import ComCommunicationManagerBase
import os


class ComCommunicationManagerConan(ComCommunicationManagerBase):
    name = "com-communication-manager.comptest"
    description = "Componenttest package of the VRTE Adative AUTOSAR Communication Management implementation"
    license = "scancode-proprietary-license"
    url = "https://bosch-denso-common@dev.azure.com/bosch-denso-common/VRTE-Communication/_git/com-aap-communication-manager"
    revision = "auto"
    author = "COM"

    def requirements(self):
        for requiredpackage in self.comptest_requirements:
            self.requires(requiredpackage)
    
    def source(self):
        super().source()
        git = tools.Git()
        git.checkout(self._vrte_branch, 'recursive')

    def build(self):
        cmake = CMake(self)
        cmake.configure(source_folder=".", build_folder=self._build_dir)
        cmake.build(target="CTs")

        # Install the CTs
        self.run('cmake --install ' + self._build_dir + ' --component COM_TEST_CT')
        # Install the daemons
        self.run('cmake --install ' + self._build_dir + ' --component daemon.runtime')
        # Install the libs
        self.run('cmake --install ' + self._build_dir + ' --component lib.runtime')
        

    def package(self):
        """ Package all artifacts. """
        # Copy SW binary stuff
        self.copy("*", src=self._bin_dir, excludes=('**/test/*', '**/tests/*', 'test/*'))
        # Copy test binaries for SYS.4 
        # temporary solution until Binary test package is introduced
        #self.copy(os.path.join("share", "tests","VRTE_BT", "IT_IPC","*"), src=self._bin_dir)
