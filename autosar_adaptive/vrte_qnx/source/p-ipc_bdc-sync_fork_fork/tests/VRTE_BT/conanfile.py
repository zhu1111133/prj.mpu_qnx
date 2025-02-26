from conans import ConanFile, CMake, tools
import os
import sys
from pathlib import Path

sys.path.append(str(Path(__file__).resolve().parent.parent.parent))
from conanfile_base_pipc import PipcBase

class PipcBinaryTestConan(PipcBase):
    name = "pipc-bt"
    description = "PIPC Binary Tests"
    url = "https://dev.azure.com/bosch-denso-common/VRTE-Communication/_git/com-aap-communication-manager"

    def requirements(self):
        for requiredpackage in self.binarytest_requirements:
            self.requires(requiredpackage)

        self.download_extra_requirements()

    def source(self):
        super().source()
        git = tools.Git()
        git.checkout(self._vrte_branch, 'recursive')

    def build(self):
        definitions = {
            "PIPC_BUILD_STANDALONE": self.options.PIPC_BUILD_STANDALONE,
            "PIPC_USE_ARA_DEPS": "ON"
        }
        cmake = CMake(self)
        cmake.configure(source_folder=".", build_folder=self._build_dir, defs=definitions)
        # Custom target for all BTs to be done
        # cmake.build(target='bt')
        # cmake.install()

    def package(self):
        """ Package all BT artifacts. """
        self.copy(os.path.join("_bt", "*"), src=".")
        self.copy(os.path.join("pytatoo_bt.ini"), src=".")
