import os
from conanfile_base import ConanCryptoBase


class CryptoConanSoftCompTest(ConanCryptoBase):
    name = ConanCryptoBase.name + ".softComptest"
    description = "Software component tests package for " + ConanCryptoBase.name

    build_definitions = {
        "ENABLE_TESTS": True,
        "ENABLE_SCT": True
    }

    def build(self):
        super().build(definitions=CryptoConanSoftCompTest.build_definitions)

    def requirements(self):
        for requiredpackage in self.comptest_requirements:
            self.requires(requiredpackage)

    def package(self):
        self.copy("**/*_SCT", src=os.path.join(self._bin_dir), keep_path=False)
