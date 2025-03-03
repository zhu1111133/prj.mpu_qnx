# this class builds the unit test executables

import os
from conanfile_base import ConanCryptoBase


class ConanCryptoApiUnitTest(ConanCryptoBase):
    name = ConanCryptoBase.name + ".unittest"
    description = "Unit tests package for " + ConanCryptoBase.name
    exports = "conanfile_api_unittest.py"

    build_definitions = {
        "ENABLE_TESTS": True,
        "ENABLE_API_UT": True,
        "ENABLE_SCT": False,
        "ENABLE_BT": False,
        "DO_COVERAGE": True,
    }

    def build(self):
        super().build(definitions=ConanCryptoApiUnitTest.build_definitions)

    def requirements(self):
        for requiredpackage in self.unittest_requirements:
            self.requires(requiredpackage)
        if self.options.USE_UCM:
            self.requires("ucms-ipc/4.7.2@vrte-ci-prj10/stable")

    def package(self):
        self.copy("**/*_UT", src=os.path.join(self._build_dir), keep_path=False)
