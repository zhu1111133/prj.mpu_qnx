from conans import CMake, ConanFile
from conan_requirements import *
import configparser
from pathlib import Path

class NmAapNetworkManagerConan(ConanFile):
    name = "nm-network-manager"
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

        if self.settings.os == "Neutrino" and \
           self.settings.arch == "x86_64" and \
           self.options.coverage == 'ON': # CTC is supported only for QNX x86_64 but can be user-disabled
            code_coverage = "ON"
        else:
            code_coverage = "OFF"

        definitions = {
            "COM_FTL_DIR" : ftl_dir,
            "build_generated_code": "ON",
            "build_binary_tests": "OFF",
            "build_component_tests": "OFF",
            "build_unit_tests": "OFF",
            "coverage": code_coverage
        }
        cmake = CMake(self)
        cmake.configure(source_folder=".", build_folder=self._build_dir, defs=definitions)
        cmake.build()
        self.run('cmake --install ' + self._build_dir + ' --component daemon.runtime')
        self.run('cmake --install ' + self._build_dir + ' --component lib.dev')
        self.run('cmake --install ' + self._build_dir + ' --component NM_TEST_UT')
        self.run('cmake --install ' + self._build_dir + ' --component NM_TEST_CT')
        self.run('cmake --install ' + self._build_dir + ' --component NM_TEST_BT')

    def package(self):
        """ Conan package method. """
        super().package()
        self.copy(pattern=f"deployment-ruleset-{self.name}.yaml", dst="integration", src="integration", keep_path=False)

    def package_info(self):
        dsl_dir = Path(self.package_folder, 'studioartifacts', 'dsls')
        self.user_info.dsls = [str(dsl) for dsl in dsl_dir.glob('*.ecucfgdsl')]
