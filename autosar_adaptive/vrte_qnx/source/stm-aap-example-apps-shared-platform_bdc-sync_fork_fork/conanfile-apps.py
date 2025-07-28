'''
(C) 2020-2021 Robert Bosch GmbH.
The reproduction, distribution and utilization of this file as
well as the communication of its contents to others without express
authorization is prohibited. Offenders will be held liable for the
payment of damages. All rights reserved in the event of the grant
of a patent, utility model or design.
'''

from conans import ConanFile, CMake

class StmTestPrpApps(ConanFile):
    name = "stm-test-prp-apps"
    description = "State Management Service for AUTOSAR Adaptive Platform - Test PRP Applications"
    license = "proprietary"
    url = "https://dev.azure.com/bosch-denso-common/VRTE-StateManagement/_git/stm-aap-example-apps-shared-platform"

    # Settings must relate to ~/.conan/settings.yml and be a subset, are parameterized by the profile
    settings = "os", "arch", "compiler"
    # generators maintained in base class

    # Add vrte base logic
    python_requires = "vrte-conan-base/1.8.1@vrte-ci/stable"
    python_requires_extend = "vrte-conan-base.VRTEBase"

    options = {
        "ARA_VERSION" : ["ar-21-11"],
        "CM_ACTIVATED": ["true", "false"],
        "safety": [True, False]
        }

    default_options = {
        "ARA_VERSION" : "ar-21-11",
        "CM_ACTIVATED" : "false",
        "safety": False
        }

    def config_options(self):
        if self.settings.os == "Linux":
            del self.options.safety

    def requirements(self):
        self.requires(f"core-types/4.1.6@vrte-ci-prj10/stable")
        self.requires(f"com-communication-manager/11.3.3@vrte-ci-prj10/stable")
        self.requires(f"log-framework-if/5.2.14@vrte-ci-prj10/stable")
        self.requires(f"log-dlt-lib/5.0.20@vrte-ci-prj10/stable")
        self.requires(f"dia-diagnostic-manager/13.1.1@vrte-ci-prj10/stable")
        self.requires(f"exm-executionclient-lib/8.2.2@vrte-ci-prj10/stable")
        self.requires(f"stm-project-if/10.0.3@vrte-ci-prj10/stable")

    def _configure_cmake(self, definitions:dict={}):
        cmake = CMake(self)
        cmake.definitions.update(definitions)
        self.output.info('cmake.definitions')
        self.output.info(cmake.definitions)
        cmake.verbose = False
        cmake.configure(source_folder=".", build_folder=self._build_dir)
        return cmake

    def build(self):
        self.output.info(f'self.options.ARA_VERSION: {self.options.ARA_VERSION}')
        self.output.info(f'self.options.CM_ACTIVATED: {self.options.CM_ACTIVATED}')
        cmake = self._configure_cmake(definitions={"ARA_VERSION":self.options.ARA_VERSION,
                                                   "CM_ACTIVATED":self.options.CM_ACTIVATED})
        cmake.build(target='install')

    def package(self):
        """ Conan package method. """
        super().package()
        self.copy(pattern=f"deployment-ruleset-{self.name}.yaml", dst="integration", src="integration", keep_path=False)
