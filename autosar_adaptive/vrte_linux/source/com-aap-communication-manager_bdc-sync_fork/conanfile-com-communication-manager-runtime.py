from conans import CMake, ConanFile, tools # pylint: disable=import-error
from conanfile_base import ComCommunicationManagerBase
import os


class ComCommunicationManagerConan(ComCommunicationManagerBase):
    name = "com-communication-manager-runtime"
    description = "Runtime package of the VRTE Adative AUTOSAR Communication Management implementation"
    license = "Dummy"
    url = "https://bosch-denso-common@dev.azure.com/bosch-denso-common/VRTE-Communication/_git/com-aap-communication-manager"

    def requirements(self):
        for requiredpackage in self.runtime_requirements:
            self.requires(requiredpackage)

    def source(self):
        super().source()
        git = tools.Git()
        git.checkout(self._vrte_branch, 'recursive')

    def build(self):
        definitions = {
            "COM_USE_CUSTOM_DSL": self.options.COM_USE_CUSTOM_DSL, # pylint: disable=no-member
            "COM_USE_CUSTOM_FTLS": self.options.COM_USE_CUSTOM_FTLS # pylint: disable=no-member
        }
        cmake = CMake(self)
        cmake.configure(source_folder=".", build_folder=self._build_dir, defs=definitions)
        #Build targets to be changed with introduction of P-IPC
        cmake.build(target="roudi_json")
        cmake.build(target="someip_domain_gateway")
        self.run('cmake --install ' + self._build_dir + ' --component lib.runtime')

    def package(self):
        """ Package all artifacts. """
        # Copy SW binary stuff
        self.copy("*", src=self._bin_dir)
        
