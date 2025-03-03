import os
from conanfile_base import ConanCryptoBase


class CryptoProviderSDK(ConanCryptoBase):
    name = "crypto-provider-sdk"
    description = "crypto provider sdk for third party libraries"

    build_definitions = {
        "ENABLE_API": True,
        "ENABLE_SDK": True,
    }

    def build(self):
        super().build(definitions=CryptoProviderSDK.build_definitions)
        self.run("mkdir -p _bin/include")
        self.run("tools/prepare_sdk.py source _bin/include")

    def requirements(self):
        for requiredpackage in self.lib_requirements:
            self.requires(requiredpackage)

    def package(self):
        artifacts_folder = "_bin"
        self.copy("*", src=artifacts_folder)
