#!/usr/bin/env python3
"""
Conan recipe package for CtcTooling
"""
import os
from conans import ConanFile, tools


class GoogletestConan(ConanFile):
    """
    Googletest VRTE library
    """

    name = "googletest-vrte"
    description = "googletest"
    author = "Test tooling"
    license = "scancode-proprietary-license"
    url = "https://bosch-denso-common@dev.azure.com/bosch-denso-common/VRTE-Infrastructure/_git/vrte-googletest"

    settings = "os", "arch", "compiler"

    # Add vrte base logic
    python_requires = "vrte-conan-base/1.8.1@vrte-ci/stable"
    python_requires_extend = "vrte-conan-base.VRTEBase"

    options = {"BUILD_GMOCK": "ANY",
               "shared": [True, False],
               "safety": [True, False]}
    default_options = {"shared": True, "safety": False}

    def config_options(self):
        if self.settings.os == "Linux":
            del self.options.safety

    def build(self):
        """
        Conan build method.
        """
        if self.options.shared == True:
            shared_lib = {"VRTE_SHAREDLIB": True}

        super().build(definitions=shared_lib, verbose=True)

    def package(self):
        """
        Conan package method.
        """
        super().package()
        self.copy(
            pattern=f"deployment-ruleset-{self.name}.yaml",
            dst="integration",
            src="integration",
            keep_path=False,
        )

    def source(self):
        git = tools.Git()
        git.clone(self.url)

    def export(self):
        """ Add SBOM snippet to conan recipe """
        self.copy("spdx/googletest.spdx.yaml")
