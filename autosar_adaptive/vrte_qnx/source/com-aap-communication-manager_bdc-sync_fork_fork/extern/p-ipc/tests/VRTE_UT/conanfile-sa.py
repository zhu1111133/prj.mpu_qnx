import os
import sys
from pathlib import Path

from conans import CMake, ConanFile, tools
sys.path.append(str(Path(__file__).resolve().parent.parent.parent))
from conanfile_base_pipc import PipcBase



class PipcSoftwareUnitTestConan(PipcBase):
    name = "pipc-sa-ut"
    description = "PIPC-SA Unit Tests"
    url = "https://bosch-denso-common@dev.azure.com/bosch-denso-common/VRTE-Communication/_git/p-ipc"

    def requirements(self):
        for requiredpackage in self.unittest_requirements:
            self.requires(requiredpackage)

    def source(self):
        super().source()
        git = tools.Git()
        git.checkout(self._vrte_branch, 'recursive')

    def build(self):
        definitions = {
            "PIPC_BUILD_STANDALONE": "OFF",
            "PIPC_USE_ARA_DEPS": "OFF"
        }
        cmake = CMake(self)
        cmake.configure(source_folder="../../", build_folder=self._build_dir, defs=definitions)
        # Custom target for all BTs to be done
        cmake.build()
        cmake.install()

    def package(self):
        """ Package all artifacts. """
        self.copy(os.path.join("_ut", "*"), src=".")
        self.copy(os.path.join("_test_reports", "_ut_reports", "*"), src=".")
