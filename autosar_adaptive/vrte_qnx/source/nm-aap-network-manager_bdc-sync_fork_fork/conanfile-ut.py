from conans import ConanFile, CMake
import os
import sys
from six import StringIO
from pathlib import Path
sys.path.append(os.path.dirname(os.path.dirname(os.path.dirname(__file__))))
from conan_requirements import *

class NmUnitTestConan(ConanFile):
    name = "nm-network-manager.unittest"
    description = "<Dummy>"
    license = "scancode-proprietary-license"
    url = "https:/dev.azure.com/bosch-denso-common/VRTE-NetworkManagement/_git/nm-aap-network-manager"

    exports = "conan_requirements.py"
    # Settings must relate to ~/.conan/settings.yml and be a subset, are parameterized by the profile
    settings = "os", "arch", "compiler"
    # generators maintained in base class

    # Add vrte base logic
    python_requires = vrte_conan_base_requirement
    python_requires_extend = "vrte-conan-base.VRTEBase"

    options = {
        "ARA_VERSION" : ["ar-20-11", "ar-21-11"],
        "coverage" : ["ON", "OFF"]
    }
    default_options = {
        "ARA_VERSION" : "ar-21-11",
        "coverage" : "ON"
    }
    def requirements(self):
        self.requires(core_types_requirement)
        self.requires(com_communication_manager_requirement)
        self.requires(log_framework_if_requirement)
        self.requires(exm_executionclient_lib_requirement)
        self.requires(flatcfg_lib_requirement)

    def build_requirements(self):
        self.build_requires(ctc_requirement, force_host_context=True)
        self.build_requires(flatbuffers_requirement, force_host_context=True)
        self.build_requires(googletest_vrte_requirement, force_host_context=True)
        self.build_requires(vrte_fs_processor_cli_requirement, force_host_context=True)

    def _configure_cmake(self, definitions:dict={}):
        cmake = CMake(self)
        cmake.definitions.update(definitions)
        # Use the root folder as source folder
        cmake.configure(source_folder="./", build_folder=self._build_dir)
        return cmake

    def build(self):
        if self.settings.os == "Neutrino" and \
           self.settings.arch == "x86_64" and \
           self.options.coverage == 'ON': # CTC is supported only for QNX x86_64 but can be user-disabled
            code_coverage = "ON"
        else:
            code_coverage = "OFF"
        cmake = self._configure_cmake(
          definitions={
            "coverage": code_coverage,
            "build_unit_tests": "ON"
          }
        )
        cmake.build(target='ut')
        self.run('cmake --install ' + self._build_dir + ' --component NM_TEST_UT')

    def package(self):
        """ Conan package method. """
        super().package()
        self.copy(pattern=f"deployment-ruleset-{self.name}.yaml", dst="integration", src="integration", keep_path=False)

