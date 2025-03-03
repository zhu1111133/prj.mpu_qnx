from pathlib import Path
from conans import CMake, ConanFile, tools # pylint: disable=import-error
from conanfile_base import ComCommunicationManagerBase
import os
import shutil

class ComCommunicationManagerConan(ComCommunicationManagerBase):
    name = "com-communication-manager"
    description = "Full package of the VRTE Adative AUTOSAR Communication Management implementation"
    license = "Dummy"
    url = "https://bosch-denso-common@dev.azure.com/bosch-denso-common/VRTE-Communication/_git/com-aap-communication-manager"

    def requirements(self):
        for requiredpackage in self.conan_requirements:
            self.requires(requiredpackage)

    def source(self):
        super().source()
        git = tools.Git()
        git.checkout(self._vrte_branch, 'recursive')

    def build(self):
        definitions = {
            "COM_ENABLE_COVERAGE_CTC": self.options.COM_ENABLE_COVERAGE_CTC, # pylint: disable=no-member
            "ARA_VERSION": self.options.ARA_VERSION, # pylint: disable=no-member
            "COM_USE_CUSTOM_DSL": self.options.COM_USE_CUSTOM_DSL, # pylint: disable=no-member
            "COM_USE_CUSTOM_FTLS": self.options.COM_USE_CUSTOM_FTLS # pylint: disable=no-member
        }
        cmake = CMake(self)
        cmake.configure(source_folder=".", build_folder=self._build_dir, defs=definitions)
        cmake.build()
        cmake.install()
        # Installing the test binaries is required due to the bash test framework taking them out of _bin.
        # These calls can be removed once the bash framework is not used anymore.
        self.run('cmake --install ' + self._build_dir + ' --component COM_TEST_UT')
        self.run('cmake --install ' + self._build_dir + ' --component COM_TEST_IT')
        self.run('cmake --install ' + self._build_dir + ' --component COM_TEST_CT')

    def package(self):
        """Package all artifacts."""
        # Copy SW binary stuff
        self.copy("*", src=self._bin_dir, excludes=('**/test/*', '**/tests/*', 'test/*'))
        self.copy(pattern=f"deployment-ruleset-{self.name}.yaml", dst="integration", src="integration", keep_path=False)
        # Copy test binaries for SYS.4 
        # temporary solution until Binary test package is introduced
        self.copy(os.path.join("share", "tests","BTs", "BT_IPC","*"), src=self._bin_dir)

    def package_info(self):
        """ Add package info """
        self.cpp_info.libs = tools.collect_libs(self)
        # path to cmake modules provided by this pkg
        self.cpp_info.builddirs.append("lib/cmake/com-communication-manager")
        # add ecucfgdsl information to this package
        dsl_dir = Path(self.package_folder,  'templates', 'dsls')
        self.user_info.dsls = [str(dsl) for dsl in dsl_dir.glob('*.ecucfgdsl')]
        ftl_dir = Path(self.package_folder, 'templates', 'com-aap-generator-templates')
        self.user_info.ftl_dir = str(ftl_dir)

    def generate(self):
        """Generate additional files for the project."""
        # Poor man's toolchain generator for cmake: Copy the VRTE file to conan_toolchain.cmake
        shutil.copyfile(self.env["CONAN_CMAKE_TOOLCHAIN_FILE"], "conan_toolchain.cmake")
