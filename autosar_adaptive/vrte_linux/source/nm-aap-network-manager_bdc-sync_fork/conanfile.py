from conans import CMake, ConanFile
from conan_requirements import *
import configparser

class NmAapNetworkManagerConan(ConanFile):
    name = "nm-network-manager"
    description = "<Dummy>"
    license = "<Dummy>"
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
        "coverage" : ["ON", "OFF"]
    }
    default_options = {
        "ARA_VERSION" : "ar-21-11",
        "coverage" : "OFF"
    }

    def requirements(self):
        self.requires(core_types_requirement)
        self.requires(com_communication_manager_requirement)
        self.requires(log_framework_if_requirement)
        self.requires(exm_executionclient_lib_requirement)
        self.requires(flatcfg_lib_requirement)
        self.requires(safe_json_parser_lib_requirement)

    def build_requirements(self):
        self.build_requires(flatbuffers_requirement, force_host_context=True)
        self.build_requires(googletest_vrte_requirement, force_host_context=True)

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

        definitions = {
            "COM_FTL_DIR" : ftl_dir
        }
        cmake = CMake(self)
        cmake.configure(source_folder=".", build_folder=self._build_dir, defs=definitions)
        cmake.build()
        cmake.install()

    def package(self):
        """ Conan package method. """
        super().package()
        self.copy(pattern=f"deployment-ruleset-{self.name}.yaml", dst="integration", src="integration", keep_path=False)
