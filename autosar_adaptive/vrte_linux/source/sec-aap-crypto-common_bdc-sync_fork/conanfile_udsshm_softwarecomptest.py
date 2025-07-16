import os
from conanfile_base import ConanCryptoUdsShmBase


class CryptoUdsShmConanSoftCompTest(ConanCryptoUdsShmBase):
    name = ConanCryptoUdsShmBase.name + ".softComptest"
    description = "Software component tests package for " + ConanCryptoUdsShmBase.name

    build_definitions = {
        "ENABLE_API": False,
        "ENABLE_DAEMON": False,
        "ENABLE_TESTS": True,
        "ENABLE_UT": False,
        "ENABLE_QT": False,
        "ENABLE_SCT": True,
    }

    def build(self):
        super().build(definitions=CryptoUdsShmConanSoftCompTest.build_definitions)

    def package(self):
        self.copy("**/*_SCT", src=os.path.join(self._bin_dir), keep_path=False)
