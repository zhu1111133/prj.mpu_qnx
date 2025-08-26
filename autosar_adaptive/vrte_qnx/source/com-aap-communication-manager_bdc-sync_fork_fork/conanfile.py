from pathlib import Path
from conans import CMake, ConanFile, tools # pylint: disable=import-error
from conanfile_base_com import ComCommunicationManagerBase
import os
import shutil

class ComCommunicationManagerConan(ComCommunicationManagerBase):
    name = "com-communication-manager.ALL"
    description = "Convenience recipe for developers, wanting to build ALL (SW_BIN, UTs, CTs, BTs)"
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
        definitions = {
            "ARA_VERSION": self.options.ARA_VERSION,# pylint: disable=no-member
        }
        cmake = CMake(self)
        cmake.configure(source_folder=".", build_folder=self._build_dir, defs=definitions)
        cmake.build()
        self.run('cmake --install ' + self._build_dir + ' --component lib.dev')
        self.run('cmake --install ' + self._build_dir + ' --component lib.runtime')
        self.run('cmake --install ' + self._build_dir + ' --component daemon.runtime')
        # Installing the test binaries 
        self.run('cmake --install ' + self._build_dir + ' --component COM_TEST_UT')
        self.run('cmake --install ' + self._build_dir + ' --component COM_TEST_CT')
        self.run('cmake --install ' + self._build_dir + ' --component COM_TEST_BT')
        self.run('cmake --install ' + self._build_dir + ' --component com_examples_heap_free')

    def generate(self):
        """Generate additional files for the project."""
        # Poor man's toolchain generator for cmake: Copy the VRTE file to conan_toolchain.cmake
        shutil.copyfile(self.env["CONAN_CMAKE_TOOLCHAIN_FILE"], "conan_toolchain.cmake")
