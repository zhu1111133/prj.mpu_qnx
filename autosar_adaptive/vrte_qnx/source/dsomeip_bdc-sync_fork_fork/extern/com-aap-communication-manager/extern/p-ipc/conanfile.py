from conans import ConanFile, tools # pylint: disable=import-error
from conanfile_base_pipc import PipcBase
import shutil

class PipcConan(PipcBase):
    name = "pipc"
    description = "PIPC"
    url = "https://bosch-denso-common@dev.azure.com/bosch-denso-common/VRTE-Communication/_git/p-ipc"

    def requirements(self):
        for requiredpackage in self.pipc_requirements:
            self.requires(requiredpackage)

        self.download_extra_requirements()

    def source(self):
        super().source()
        git = tools.Git()
        git.checkout(self._vrte_branch, 'recursive')

    def build(self):
        super().build({
            "PIPC_BUILD_STANDALONE": self.options.PIPC_BUILD_STANDALONE,
            "PIPC_USE_ARA_DEPS": "ON"
        })

    def package(self):
        # We release an empty package, the related pipeline is only for running tests and releasing stable documentation
        # self.copy("*", src=self._bin_dir, excludes=('**/test/*', '**/tests/*', 'test/*'))
        # self.copy(pattern=f"deployment-ruleset-{self.name}.yaml", dst="integration", src="integration", keep_path=False)
        pass

    def generate(self):
        # Poor man's toolchain "generator": Copy the VRTE file to conan_toolchain.cmake
        shutil.copyfile(self.env["CONAN_CMAKE_TOOLCHAIN_FILE"], "conan_toolchain.cmake")
