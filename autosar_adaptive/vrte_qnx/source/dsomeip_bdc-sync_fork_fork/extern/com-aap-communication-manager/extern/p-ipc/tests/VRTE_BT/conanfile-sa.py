from conans import ConanFile, CMake, tools
import os
import sys
from pathlib import Path

sys.path.append(str(Path(__file__).resolve().parent.parent.parent))
from conanfile_base_pipc import PipcBase

class PipcBinaryTestConan(PipcBase):
    name = "pipc-sa-bt"
    description = "PIPC-SA Binary Tests"
    url = "https://dev.azure.com/bosch-denso-common/VRTE-Communication/_git/com-aap-communication-manager"

    def requirements(self):
        for requiredpackage in self.binarytest_requirements:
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
        """ Package all BT artifacts. """
        self.copy(os.path.join("_bt", "*"), src=".")
        self.copy(os.path.join("pytatoo_bt.ini"), src=".")
