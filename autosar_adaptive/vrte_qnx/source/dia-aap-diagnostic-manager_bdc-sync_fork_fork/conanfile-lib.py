# @copyright 2022-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

from conans import ConanFile, CMake
import os
import sys
from pathlib import Path
sys.path.append(str(Path(__file__).resolve().parent.parent.parent))
from conan_requirements import *

class DiaDiagnosticManagerLibConan(ConanFile):
    name = "dia-diagnostic-manager-lib"
    description = "Library implementing the AUTOSAR Adaptive Diagnostic Management API."
    license = "scancode-proprietary-license"
    url = "https://bosch-denso-common@dev.azure.com/bosch-denso-common/VRTE-DiagnosticManagement/_git/dia-aap-diagnostic-manager"
    revision = "auto"
    author = "DIA"

    exports = "conan_requirements.py"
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

    def requirements(self):
        self.requires(com_communication_manager_requirement)
        self.requires(core_types_requirement)
        self.requires(exm_executionclient_lib_requirement)
        self.requires(flatcfg_lib_requirement)
        self.requires(log_framework_if_requirement)
        self.requires(vrte_fs_processor_cli_requirement)

    def build_requirements(self):
        self.build_requires(ctc_requirement, force_host_context=True)
        self.build_requires(gitversion_dotnet_requirement)
        self.build_requires(googletest_vrte_requirement, force_host_context=True)
        self.build_requires(vrte_fs_processor_cli_requirement)

    def _configure_cmake(self, definitions:dict={}):
        cmake = CMake(self)
        cmake.definitions.update(definitions)
        cmake.configure(source_folder="libs/rb-diag/", build_folder=self._build_dir)
        return cmake

    def build(self):
        os.system('ln -sf ../../conanbuildinfo.cmake libs/rb-diag/conanbuildinfo.cmake')
        cmake = self._configure_cmake(definitions={"BUILD_COVERAGE":"ctc", "ARA_VERSION": self.options.ARA_VERSION})
        cmake.build(target="rb-diag")
        # no install - by intention an empty conan package is created
        # lib is released together with the daemon in the dia-diagnostic-manager conan package
        os.system('mkdir _bin') # to fix pipeline step
        #self.run('cmake --install _build --component lib.dev')
        #self.run('cmake --install _build --component lib.runtime')
