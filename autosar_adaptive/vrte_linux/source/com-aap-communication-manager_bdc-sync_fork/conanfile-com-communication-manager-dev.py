from conans import CMake, ConanFile, tools # pylint: disable=import-error
from conanfile_base import ComCommunicationManagerBase
import os


class ComCommunicationManagerConan(ComCommunicationManagerBase):
    name = "com-communication-manager-dev"
    description = "Dev package of the VRTE Adative AUTOSAR Communication Management implementation"
    license = "Dummy"
    url = "https://bosch-denso-common@dev.azure.com/bosch-denso-common/VRTE-Communication/_git/com-aap-communication-manager"

    def requirements(self):
        for requiredpackage in self.dev_requirements:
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
        cmake.build(target="com-communication-manager")
        self.run('cmake --install ' + self._build_dir + ' --component lib.dev')

    def package(self):
        """ Package all artifacts. """
        # Copy SW binary stuff
        self.copy("*", src=self._bin_dir, excludes=('**/test/*', '**/tests/*', 'test/*'))
        # Copy test binaries for SYS.4 
        # temporary solution until Binary test package is introduced
        self.copy(os.path.join("share", "tests","BTs", "IT_IPC","*"), src=self._bin_dir)

    def package_info(self):
        """ Add package info """
        # libraries defined manually in correct order (as defined in com-communication-managerConfig.cmake), because if collected automatically by conan (tools.collect_libs(self))
        # the order is not correct and lead to link errors since the libraries are interdependent and need to be linked in specific order
        self.cpp_info.libs = ["binding", "binding_iox", "com_s2s", "someip_log", "e2e", "service_deployment", "iceoryx_posh", "iceoryx_utils", "iceoryx_platform", "ara_com"]
        # path to cmake modules provided by this pkg
        self.cpp_info.builddirs.append("lib/cmake/com-communication-manager")
