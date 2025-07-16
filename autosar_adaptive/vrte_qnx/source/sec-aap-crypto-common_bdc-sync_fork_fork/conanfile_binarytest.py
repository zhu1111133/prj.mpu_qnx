import os
from conanfile_base import ConanCryptoBase


class CryptoConanBinaryTest(ConanCryptoBase):
    name = ConanCryptoBase.name + ".binarytest"
    description = "Qualification tests package for " + ConanCryptoBase.name

    build_definitions = {
        "ENABLE_API": True,
        "ENABLE_DAEMON": True,
        "ENABLE_TESTS": True,
        "ENABLE_BT": True,
    }

    def build(self):
        super().build(definitions=CryptoConanBinaryTest.build_definitions)

    def requirements(self):
        for requiredpackage in self.binarytest_requirements:
            self.requires(requiredpackage)
        if self.options.USE_UCM:
            self.requires("ucms-ipc/4.7.2@vrte-ci-prj10/stable")

    def package(self):
        self.copy("**/*_QT", src=os.path.join(self._bin_dir), keep_path=False)
