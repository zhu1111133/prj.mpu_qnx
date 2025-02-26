from conans import ConanFile, CMake
import os
import sys
from pathlib import Path
sys.path.append(str(Path(__file__).resolve().parent.parent.parent))
from conan_requirements import *

class DiaDiagnosticManagerLibConan(ConanFile):
    name = "dia-lib"
    description = "Library implementing the AUTOSAR Adaptive Diagnostic Management API."
    license = "proprietary"
    url = "https://bosch-denso-common@dev.azure.com/bosch-denso-common/VRTE-DiagnosticManagement/_git/dia-aap-diagnostic-manager"
    revision = "auto"
    author = "DIA"

    # Settings must relate to ~/.conan/settings.yml and be a subset, are parameterized by the profile

    exports = "conan_requirements.py"
    settings = "os", "arch", "compiler"
    # generators maintained in base class

    # Add vrte base logic
    python_requires = vrte_conan_base_requirement
    python_requires_extend = "vrte-conan-base.VRTEBase"

    options = {
        "ARA_VERSION" : ["ar-21-11"],
    }
    default_options = {
        "ARA_VERSION" : "ar-21-11",
    }

    def requirements(self):
        self.requires(com_communication_manager_requirement)
        self.requires(core_types_requirement)
        self.requires(exm_executionclient_lib_requirement)
        self.requires(flatcfg_lib_requirement)
        self.requires(log_framework_if_requirement)
        self.requires(per_lib_requirement)

    def build_requirements(self):
        self.build_requires(flatbuffers_requirement, force_host_context=True)
        self.build_requires(gitversion_dotnet_requirement)
        self.build_requires(googletest_vrte_requirement, force_host_context=True)

    def _configure_cmake(self, definitions:dict={}):
        cmake = CMake(self)
        cmake.definitions.update(definitions)
        cmake.configure(source_folder="../../", build_folder=self._build_dir)
        return cmake

    def build(self):
        cmake = self._configure_cmake(definitions={"ARA_VERSION": self.options.ARA_VERSION})
        cmake.build(target="rb-diag")
        self.run('cmake --install _build --component lib.dev')
        self.run('cmake --install _build --component lib.runtime')