# @copyright 2023-2024 ETAS GmbH. All rights reserved.

from conans import ConanFile, CMake

class DiaDiagnosticManagerConanTest(ConanFile):
    name = "dia-diagnostic-manager-test"
    description = "Diagnostic example application"
    license = "scancode-proprietary-license"
    url = "https://bosch-denso-common@dev.azure.com/bosch-denso-common/VRTE-DiagnosticManagement/_git/dia-aap-diagnostic-manager"
    revision = "auto"
    author = "DIA"

    # Settings must relate to ~/.conan/settings.yml and be a subset, are parameterized by the profile
    settings = "os", "arch", "compiler"
    # generators maintained in base class

    # Add vrte base logic
    python_requires = f'vrte-conan-base/2.0.0@vrte-ci/stable'
    python_requires_extend = "vrte-conan-base.VRTEBase"

    options = {
        "ARA_VERSION" : ["ar-21-11"],
        "safety": [True, False]
    }
    default_options = {
        "ARA_VERSION" : "ar-21-11",
        "safety": False
    }

    def config_options(self):
        if self.settings.os == "Linux":
            del self.options.safety

    def requirements(self):
        self.requires(self.tested_reference_str)

    def _configure_cmake(self, definitions:dict={}):
        cmake = CMake(self)
        cmake.configure(source_folder=".", build_folder=self._build_dir)
        return cmake

    def build(self):
        cmake = self._configure_cmake()
        cmake.build()

    def test(self):
        print ("Application successfully built")
