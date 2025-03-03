'''
(C) 2020-2021 Robert Bosch GmbH.
The reproduction, distribution and utilization of this file as
well as the communication of its contents to others without express
authorization is prohibited. Offenders will be held liable for the
payment of damages. All rights reserved in the event of the grant
of a patent, utility model or design.
'''

from conans import ConanFile

class StmProjectIf(ConanFile):
    name = "stm-project-if"
    description = "State Management Service for AUTOSAR Adaptive Platform - Public Interface"
    license = "scancode-proprietary-license"
    url = "https://bosch-denso-common@dev.azure.com/bosch-denso-common/VRTE-StateManagement/_git/stm-project-shared-platform-if"

    settings = "os", "arch", "compiler"

    python_requires = "vrte-conan-base/1.8.1@vrte-ci/stable"
    python_requires_extend = "vrte-conan-base.VRTEBase"

    options = {"ARA_VERSION": ["ar-21-11"],
               "CM_ACTIVATED": ["true", "false"],
               "safety": [True, False]}
    default_options = {"ARA_VERSION": "ar-21-11",
                       "CM_ACTIVATED": "false",
                       "safety": False}

    def config_options(self):
        if self.settings.os == "Linux":
            del self.options.safety

    def build(self):
        super().build()

    def package_id(self):
        self.info.header_only()

    def package(self):
        """ Conan package method. """
        super().package()
        self.copy(pattern=f"deployment-ruleset-{self.name}.yaml", dst="integration", src="integration", keep_path=False)
