from pathlib import Path
from conans import CMake, ConanFile, tools # pylint: disable=import-error
from conanfile_base_com import ComCommunicationManagerBase
import os
import shutil

class ComCommunicationManagerConan(ComCommunicationManagerBase):
    name = "com-communication-manager"
    description = "Full package of the VRTE Adative AUTOSAR Communication Management implementation"
    license = "scancode-proprietary-license"
    url = "https://bosch-denso-common@dev.azure.com/bosch-denso-common/VRTE-Communication/_git/com-aap-communication-manager"
    revision = "auto"
    author = "COM"

    def requirements(self):
        for requiredpackage in self.com_requirements:
            self.requires(requiredpackage)

    # TODO: Override build_requirements for sw_binary package to get rid of gtest dep for sw_binary target
    # def build_requirements(self):
    #     pass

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
        cmake.build(target="SW_BIN")
        self.run('cmake --install ' + self._build_dir + ' --component lib.dev')
        self.run('cmake --install ' + self._build_dir + ' --component lib.runtime')
        self.run('cmake --install ' + self._build_dir + ' --component daemon.runtime')

    def package(self):
        """Package all artifacts."""
        # Copy SW binary stuff
        self.copy("*", src=self._bin_dir, excludes=('**/test/*', '**/tests/*', 'test/*'))
        self.copy(pattern=f"deployment-ruleset-{self.name}.yaml", dst="integration", src="integration", keep_path=False)

    def package_info(self):
        """ Add package info """
        self.cpp_info.libs = tools.collect_libs(self)
        # path to cmake modules provided by this pkg
        self.cpp_info.builddirs.append("lib/cmake/com-communication-manager")
        # add ecucfgdsl information to this package
        dsl_dir = Path(self.package_folder,  'studioartifacts', 'dsls')
        self.user_info.dsls = [str(dsl) for dsl in dsl_dir.glob('*.ecucfgdsl')]
        arxml_dir = Path(self.package_folder,  'share', 'arxmls')
        self.user_info.arxmls = [str(arxml) for arxml in arxml_dir.glob('*.arxml')]
        ftl_dir = Path(self.package_folder, 'templates', 'com-aap-generator-templates')
        self.user_info.ftl_dir = str(ftl_dir)

    def generate(self):
        """Generate additional files for the project."""
        # Poor man's toolchain generator for cmake: Copy the VRTE file to conan_toolchain.cmake
        shutil.copyfile(self.env["CONAN_CMAKE_TOOLCHAIN_FILE"], "conan_toolchain.cmake")

    def export(self):
        self.copy("spdx/MPMCQueue.spdx.yaml")
        self.copy("spdx/SPSCQueue.spdx.yaml")
