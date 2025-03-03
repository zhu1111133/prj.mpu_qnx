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
    python_requires = "vrte-conan-base/1.2.0@vrte-ci/tools"
    python_requires_extend = "vrte-conan-base.VRTEBase"

    options = {"ARA_VERSION": ["ar-21-11"]}
    default_options = {"ARA_VERSION": "ar-21-11"}

    def requirements(self):
        self.requires(f"core-types/1.4.6@vrte-ci-prj4/testing")
        self.requires(f"com-communication-manager/7.1.1-rc.1@vrte-ci-prj4/testing")
        self.requires(f"log-framework-if/4.0.9-rc.1@vrte-ci-prj4/testing")
        self.requires(f"log-dlt-lib/4.0.8-rc.1@vrte-ci-prj4/testing")
        self.requires(f"dia-diagnostic-manager/9.1.6-rc.1@vrte-ci-prj4/testing")
        self.requires(f"exm-executionclient-lib/5.0.11-rc.1@vrte-ci-prj4/testing")
        self.requires(f"stm-project-if/7.0.2@vrte-ci-prj4/testing")

    def _configure_cmake(self, definitions:dict={}):
        cmake = CMake(self)
        cmake.definitions.update(definitions)
        self.output.info('cmake.definitions')
        self.output.info(cmake.definitions)
        cmake.verbose = True
        cmake.configure(source_folder=".", build_folder=self._build_dir)
        return cmake

    def build(self):
        cmake = self._configure_cmake({"ARA_VERSION":self.options.ARA_VERSION })
        cmake.build(target='install')

    def package(self):
        """ Conan package method. """
        super().package()
        self.copy(pattern=f"deployment-ruleset-{self.name}.yaml", dst="integration", src="integration", keep_path=False)
