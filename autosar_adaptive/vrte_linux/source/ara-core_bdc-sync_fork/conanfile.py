# ============================================================================
#  C O P Y R I G H T
# ----------------------------------------------------------------------------
#  Copyright (c) 2021-2022 by Robert Bosch GmbH. All rights reserved.
#
#  This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
#  distribution is an offensive act against international law and may be
#  prosecuted under federal law. Its content is company confidential.
# ============================================================================
from os import environ
from conans import ConanFile, tools

CONAN_USER = "vrte-ci"

class CoreTypesConan(ConanFile):
    name = "core-types"
    description = "Core Types for the AUTOSAR Adaptive Platform"
    license = "Proprietary"
    url = "https://bosch-denso-common@dev.azure.com/bosch-denso-common/VRTE-Central/_git/ara-core"
    revision = "auto"
    author = "FUN"

    # Settings must relate to ~/.conan/settings.yml and be a subset, are parameterized by the profile
    settings = "os", "arch", "compiler"
    # generators maintained in base class

    # Add vrte base logic
    python_requires = f"vrte-conan-base/1.2.0@{CONAN_USER}/tools"
    python_requires_extend = "vrte-conan-base.VRTEBase"

    options = {
        "ARA_VERSION": ["ar-21-11"],
    }
    default_options = {
        "ARA_VERSION": "ar-21-11",
    }

    def build_requirements(self):
        """ Conan build_requirements method. """
        self.build_requires(
            f"googletest-vrte/1.12.3@vrte-ci-prj4/testing", force_host_context=True)

    def build(self):
        """ Conan build method. """
        # Uses VRTEBase.build
        super().build({
            # package options
            "ARA_VERSION": self.options.ARA_VERSION,
            # build options
            "ARA_ENABLE_TESTS": environ.get('ARA_ENABLE_TESTS', default="ON"),
            "DO_COVERAGE": environ.get('DO_COVERAGE', default="ON"),
            "TREAT_WARNINGS_AS_ERRORS": environ.get('TREAT_WARNINGS_AS_ERRORS', default="OFF"),
            "BUILD_EXAMPLES": environ.get('BUILD_EXAMPLES', default="ON")
        })

    def package(self):
        """ Conan package method. """
        super().package()
        self.copy(pattern=f"deployment-ruleset-{self.name}.yaml",
                  dst="integration", src="integration", keep_path=False)

    def source(self):
        git = tools.Git()
        git.clone(self.url)
