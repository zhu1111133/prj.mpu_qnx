from conans import ConanFile, CMake
import shutil
import os

CONAN_USER = 'vrte-ci' # as per story 33299 there should be more than 5 lines after this to avoid collisions






class DsomeipConan(ConanFile):
    name = "com-someip"
    description = "AUTOSAR SOME/IP implementation"
    license = "<Dummy>"
    url = "https://bosch-denso-common@dev.azure.com/bosch-denso-common/VRTE-Communication/_git/dsomeip"

    # Settings must relate to ~/.conan/settings.yml and be a subset, are parameterized by the profile
    settings = "os", "arch", "compiler"
    # generators maintained in base class

    # Add vrte base logic
    python_requires = f"vrte-conan-base/1.2.0@{CONAN_USER}/tools"
    python_requires_extend = "vrte-conan-base.VRTEBase"

    def requirements(self):
        self.requires(f"core-types/1.4.6@vrte-ci-prj4/testing")
        self.requires(f"log-framework-if/4.0.9-rc.1@vrte-ci-prj4/testing")
        self.requires(f"log-framework-core/4.0.9-rc.1@vrte-ci-prj4/testing")
        self.requires(f"safe-json-parser-lib/2.2.6@vrte-ci-prj4/testing")

    def build_requirements(self):
        self.build_requires(f"googletest-vrte/1.12.3@vrte-ci-prj4/testing", force_host_context=True)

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
