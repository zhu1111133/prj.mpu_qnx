from conans import ConanFile, tools  # pylint: disable=import-error
from conanfile_base_pipc import PipcBase
import shutil
import os

# Workaround for Deploy stage in the SWE pipeline.
# Pipeline exports and loads recipe as conanfile.py. 
# Relative import of module fails in this case.
if os.path.basename(__file__) == "conanfile-sa.py":
    from tools.pipc_standalone.file_modifier import FileModifier


class PipcStandaloneConan(PipcBase):
    name = "pipc-sa"
    description = "PIPC Standalone version"
    url = "https://bosch-denso-common@dev.azure.com/bosch-denso-common/VRTE-Communication/_git/p-ipc"

    options = {
        "PIPC_BUILD_STANDALONE": ["ON", "OFF"],
        "safety": [True, False]
    }

    # Overwrite default_options from PipcBase to build standalone "pipc-sa"
    default_options = {
        "PIPC_BUILD_STANDALONE": "ON",
        "safety": False
    }

    def config_options(self):
        if self.settings.os == "Linux":
            del self.options.safety

    def requirements(self):
        for requiredpackage in self.pipc_requirements:
            self.requires(requiredpackage)

    def source(self):
        super().source()
        git = tools.Git()
        git.checkout(self._vrte_branch, "recursive")

    def build(self):
        # Adjust src files and CMakeLists.txt
        fm = FileModifier("src", "tests")
        fm.mod_src_files_pipc_sa()
        fm.mod_cmake_files_pipc_sa()
        fm.move_files_pipc_sa()

        super().build(
            {
                "PIPC_BUILD_STANDALONE": self.options.PIPC_BUILD_STANDALONE,
                "PIPC_USE_ARA_DEPS": "OFF"
            }
        )

    def package(self):
        self.copy(
            "*", src=self._bin_dir, excludes=("**/test/*", "**/tests/*", "test/*")
        )
        self.copy(
            pattern=f"deployment-ruleset-{self.name}.yaml",
            dst="integration",
            src="integration",
            keep_path=False
        )

    def generate(self):
        # Poor man's toolchain "generator": Copy the VRTE file to conan_toolchain.cmake
        shutil.copyfile(self.env["CONAN_CMAKE_TOOLCHAIN_FILE"], "conan_toolchain.cmake")

    def export(self):
        self.copy("spdx/MPMCQueue.spdx.yaml")
        self.copy("spdx/SPSCQueue.spdx.yaml")
