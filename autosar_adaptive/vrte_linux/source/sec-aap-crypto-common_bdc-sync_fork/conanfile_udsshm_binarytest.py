import os
from conanfile_base import ConanCryptoUdsShmBase


class CryptoUdsShmConanBinaryTest(ConanCryptoUdsShmBase):
    name = ConanCryptoUdsShmBase.name + ".binarytest"
    description = "Qualification tests package for " + ConanCryptoUdsShmBase.name

    build_definitions = {
        "ENABLE_API": True,
        "ENABLE_DAEMON": True,
        "ENABLE_TESTS": True,
        "ENABLE_UT": False,
        "ENABLE_QT": True,
        "ENABLE_SCT": False,
    }

    def build(self):
        super().build(definitions=CryptoUdsShmConanBinaryTest.build_definitions)

    def package(self):
        self.copy("**/*_QT", src=os.path.join(self._bin_dir), keep_path=False)
