from conans import CMake, ConanFile, tools # pylint: disable=import-error
from conanfile_base import ComCommunicationManagerBase
import os


class ComCommunicationManagerConan(ComCommunicationManagerBase):
    name = "com-communication-manager-unittest"
    description = "Unittest package of the VRTE Adative AUTOSAR Communication Management implementation"
    license = "Dummy"
    url = "https://bosch-denso-common@dev.azure.com/bosch-denso-common/VRTE-Communication/_git/com-aap-communication-manager"

    def requirements(self):
        for requiredpackage in self.unittest_requirements:
            self.requires(requiredpackage)

    def source(self):
        super().source()
        git = tools.Git()
        git.checkout(self._vrte_branch, 'recursive')

    def build(self):
        definitions = {
            "COM_ENABLE_COVERAGE_CTC": self.options.COM_ENABLE_COVERAGE_CTC, # pylint: disable=no-member
        }
        cmake = CMake(self)
        cmake.configure(source_folder=".", build_folder=self._build_dir, defs=definitions)
        cmake.build(target="UTs")
        self.run('cmake --install ' + self._build_dir + ' --component COM_TEST_UT')
        

    def package(self):
        """ Package all artifacts. """
        # Copy SW binary stuff
        self.copy("*", src=self._bin_dir)
        # Copy test binaries for SYS.4 
        # temporary solution until Binary test package is introduced
        #self.copy(os.path.join("share", "tests","BTs", "IT_IPC","*"), src=self._bin_dir)
        
