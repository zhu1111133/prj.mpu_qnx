# @copyright 2021-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

from conans import ConanFile, CMake
import os
from conan_requirements import *
from pathlib import Path

class DiaDiagnosticManagerConan(ConanFile):
    name = "dia-diagnostic-manager"
    description = "Daemon and library realizing the AUTOSAR Adaptive Diagnostic Management."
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
        self.requires(per_lib_requirement)
        self.requires(vrte_fs_processor_cli_requirement)

    def build_requirements(self):
        self.build_requires(ctc_requirement, force_host_context=True)
        self.build_requires(gitversion_dotnet_requirement)
        self.build_requires(googletest_vrte_requirement, force_host_context=True)
        self.build_requires(log_ecucfg_adaptor_requirement, force_host_context=True)
        self.build_requires(smc_generator_requirement, force_host_context=True)
        self.build_requires(vrte_fs_processor_cli_requirement)

    def _configure_cmake(self, definitions:dict={}):
        cmake = CMake(self)
        cmake.definitions.update(definitions)
        cmake.configure(source_folder=".", build_folder=self._build_dir)
        return cmake

    def build(self):
        cmake = self._configure_cmake(definitions={"BUILD_COVERAGE":"ctc", "ARA_VERSION": self.options.ARA_VERSION})
        cmake.install()

    def package(self):
        """ Package all artifacts. """
        # Copy SW binary stuff
        self.copy("*", src=self._bin_dir, excludes=('**/test/*', '**/tests/*', 'test/*'))
        self.copy(pattern=f"deployment-ruleset-{self.name}.yaml", dst="integration", src="integration", keep_path=False)
        # Copy test binaries for SYS.4
        # temporary solution until Binary test package is introduced
        self.copy(os.path.join("share", "test", "*"), src=self._bin_dir)

    def package_info(self):
        super().package_info()

        dsl_dir = Path(self.package_folder, 'studioartifacts/dsls')
        self.user_info.dsls = [str(dsl) for dsl in dsl_dir.glob('*.ecucfgdsl')]

        ftl_dir = Path(self.package_folder, 'studioartifacts/ftls')
        self.user_info.ftl_dir = str(ftl_dir)

        communication_deployment = Path(self.package_folder, 'share/arxml/src/generator/dia/CommunicationDeployment.java')
        self.user_info.configuration_generators = [
            str(communication_deployment),
        ]
