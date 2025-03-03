# this class builds the unit test executables

import os
from conanfile_base import ConanCryptoUdsShmBase


class ConanCryptoUdsShmUnitTest(ConanCryptoUdsShmBase):
    name = ConanCryptoUdsShmBase.name + ".unittest"
    description = "Unit tests package for " + ConanCryptoUdsShmBase.name
    exports = "conanfile_udsshm_unittest.py"

    build_definitions = {
        "ENABLE_API": False,
        "ENABLE_DAEMON": False,
        "ENABLE_TESTS": True,
        "ENABLE_UT": True,
        "ENABLE_SCT": False,
        "ENABLE_QT": False,
        "DO_COVERAGE": True,
    }

    def build(self):
        super().build(definitions=ConanCryptoUdsShmUnitTest.build_definitions)

    def package(self):
        self.copy("**/*_UT", src=os.path.join(self._build_dir), keep_path=False)
