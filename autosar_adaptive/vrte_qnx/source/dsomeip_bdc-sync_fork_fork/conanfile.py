from conans import CMake
import shutil
import os
import sys
sys.path.append(os.path.dirname(__file__))
from conanfile_someip_base import DsomeipBaseConan

CONAN_USER = 'vrte-ci' # as per story 33299 there should be more than 5 lines after this to avoid collisions






class DsomeipConan(DsomeipBaseConan):
    name = "com-someip"
    description = "AUTOSAR SOME/IP implementation"
    license = "scancode-proprietary-license"
    url = "https://bosch-denso-common@dev.azure.com/bosch-denso-common/VRTE-Communication/_git/dsomeip"

    # Settings must relate to ~/.conan/settings.yml and be a subset, are parameterized by the profile
    settings = "os", "arch", "compiler"
    # generators maintained in base class

    # Add vrte base logic
    python_requires = DsomeipBaseConan.python_requires
    python_requires_extend = DsomeipBaseConan.python_requires_extend

    options = {
        "safety": [True, False]
        }

    default_options = {
        "safety": False
        }

    def config_options(self):
        if self.settings.os == "Linux":
            del self.options.safety

    def requirements(self):
        for requirement in self.conan_requirements:
            self.requires(requirement)

    def build_requirements(self):
        self.conan_build_requirements()

    def imports(self):
        super().imports()

    def _configure_cmake(self, definitions:dict={}):
        cmake = CMake(self)
        cmake.definitions.update(definitions)
        cmake.configure(source_folder=".", build_folder=self._build_dir)
        return cmake

    def build(self):
        cmake = self._configure_cmake()
        cmake.install()

    def package(self):
        """ Conan package method. """
        super().package()
        self.copy(pattern=f"deployment-ruleset-{self.name}.yaml", dst="integration", src="integration", keep_path=False)

    def generate(self):
        """Generate additional files for the project."""
        # Poor man's toolchain generator for cmake: Copy the VRTE file to conan_toolchain.cmake
        shutil.copyfile(self.env["CONAN_CMAKE_TOOLCHAIN_FILE"], "conan_toolchain.cmake")

    def package_info(self):
        super().package_info()
