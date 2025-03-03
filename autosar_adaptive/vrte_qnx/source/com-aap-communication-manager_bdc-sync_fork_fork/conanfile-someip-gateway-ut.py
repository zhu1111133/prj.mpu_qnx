from conans import CMake, ConanFile, tools # pylint: disable=import-error
from conanfile_base_com import ComCommunicationManagerBase
import os


class ComCommunicationManagerConan(ComCommunicationManagerBase):
    name = "com-someip-gateway-unittest"
    description = "Package for the someip-domain-gateway unittests"
    license = "scancode-proprietary-license"
    url = "https://bosch-denso-common@dev.azure.com/bosch-denso-common/VRTE-Communication/_git/com-aap-communication-manager"
    revision = "auto"
    author = "COM"

    def requirements(self):
        for requiredpackage in self.unittest_requirements:
            self.requires(requiredpackage)

    def source(self):
        super().source()
        git = tools.Git()
        git.checkout(self._vrte_branch, 'recursive')

    def build(self):
        cmake = CMake(self)
        cmake.configure(source_folder=".", build_folder=self._build_dir)
        cmake.build(target="someip_gateway_UT")
        cmake.build(target="SomeIpLogger_UT")
        cmake.build(target="FlatCfgReader_UT")

        self.run('cmake --install ' + self._build_dir + ' --component someip_gateway_UT')
        self.run('cmake --install ' + self._build_dir + ' --component SomeIpLogger_UT')
        self.run('cmake --install ' + self._build_dir + ' --component FlatCfgReader_UT')
        # Install the libs
        self.run('cmake --install ' + self._build_dir + ' --component lib.runtime')
