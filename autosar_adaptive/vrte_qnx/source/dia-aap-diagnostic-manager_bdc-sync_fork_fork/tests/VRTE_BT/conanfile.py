# @copyright 2022-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

from conans import ConanFile, CMake
import sys
from pathlib import Path
sys.path.append(str(Path(__file__).resolve().parent.parent.parent))
from conan_requirements import *

class DiaDiagnosticManagerBinaryTestConan(ConanFile):
    name = "swetest-dia-diagnostic-manager-bt"
    description = "Self-contained dia-diagnostic-manager binary test package."
    license = "scancode-proprietary-license"
    url = "https://bosch-denso-common@dev.azure.com/bosch-denso-common/VRTE-DiagnosticManagement/_git/dia-aap-diagnostic-manager"
    revision = "auto"
    author = "DIA"

    exports = "../../conan_requirements.py"
    # Settings must relate to ~/.conan/settings.yml and be a subset, are parameterized by the profile
    settings = "os", "arch", "compiler"
    # generators maintained in base class

    # Add vrte base logic
    python_requires = vrte_conan_base_requirement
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

    def build_requirements(self):
        self.build_requires(com_communication_manager_requirement, force_host_context=True)
        self.build_requires(core_types_requirement, force_host_context=True)
        self.build_requires(ctc_requirement, force_host_context=True)
        self.build_requires(exm_executionclient_lib_requirement, force_host_context=True)
        self.build_requires(flatbuffers_requirement, force_host_context=True)
        self.build_requires(flatcfg_lib_requirement, force_host_context=True)
        self.build_requires(gitversion_dotnet_requirement)
        self.build_requires(googletest_vrte_requirement, force_host_context=True)
        self.build_requires(log_ecucfg_adaptor_requirement, force_host_context=True)
        self.build_requires(log_framework_if_requirement, force_host_context=True)
        self.build_requires(per_lib_requirement, force_host_context=True)
        self.build_requires(vrte_fs_processor_cli_requirement)
        self.build_requires(smc_generator_requirement)

    def _configure_cmake(self, definitions:dict={}):
        cmake = CMake(self)
        cmake.definitions.update(definitions)
        # Use the root folder as source folder
        cmake.configure(source_folder="../../", build_folder=self._build_dir)
        return cmake

    def build(self):
        #ara_version = self.options.ARA_VERSION
        cmake = self._configure_cmake(definitions={"ENABLE_VERBOSE_TRACES":"ON", "ARA_VERSION": self.options.ARA_VERSION})
        cmake.build(target='bt')
