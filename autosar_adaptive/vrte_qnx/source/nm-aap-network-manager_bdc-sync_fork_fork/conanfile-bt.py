from conans import ConanFile, CMake
import os
import sys
sys.path.append(os.path.dirname(os.path.dirname(os.path.dirname(__file__))))
from conan_requirements import *
import configparser
from pathlib import Path
from six import StringIO

class NmAapNetworkManagerBinaryTestConan(ConanFile):
    name = "nm-network-manager.bintest"
    description = "<Dummy>"
    license = "scancode-proprietary-license"
    url = "https://bosch-denso-common@dev.azure.com/bosch-denso-common/VRTE-NetworkManagement/_git/nm-aap-network-manager"

    exports = "conan_requirements.py"
    # Settings must relate to ~/.conan/settings.yml and be a subset, are parameterized by the profile
    settings = "os", "arch", "compiler"
    # generators maintained in base class

    # Add vrte base logic
    python_requires = vrte_conan_base_requirement
    python_requires_extend = "vrte-conan-base.VRTEBase"

    options = {
        "ARA_VERSION" : ["ar-20-11", "ar-21-11"],
        "coverage" : ["ON", "OFF"],
        "safety": [True, False]
    }
    default_options = {
        "ARA_VERSION" : "ar-21-11",
        "coverage" : "OFF",
        "safety": False
    }

    def config_options(self):
        if self.settings.os == "Linux":
            del self.options.safety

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
        # Parse conan information
        conanbuildinfo = configparser.ConfigParser(allow_no_value=True)
        if not conanbuildinfo.read('conanbuildinfo.txt'):
            print("Could not load conanbuildinfo.txt!", file=sys.stderr)
            sys.exit(1)

        # Get the ftl folder
        ftl_dir = conanbuildinfo['USER_com-communication-manager'].get('ftl_dir')
        if not ftl_dir:
            raise ValueError("Couldn't get com-communication-manager ftl_dir!")

        cmake = self._configure_cmake(
          definitions={
            "COM_FTL_DIR" : ftl_dir,
            "build_generated_code": "ON",
            "build_binary_tests": "ON"
          }
        )
        cmake.build(target='bt')
        self.run('cmake --install ' + self._build_dir + ' --component NM_TEST_BT')

    def package(self):
        """ Conan package method. """
        super().package()
        self.copy(pattern=f"deployment-ruleset-{self.name}.yaml", dst="integration", src="integration", keep_path=False)
