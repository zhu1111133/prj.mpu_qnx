from conanfile_base import ConanCryptoBase


# conan recipe used for local development
class ConanCryptoDev(ConanCryptoBase):
    def requirements(self):
        for requiredpackage in self.package_version.values():
            self.requires(requiredpackage)

    def build(self):
        super().build(
            definitions={
                "ENABLE_DAEMON": True,
                "ENABLE_API": True,
                "ENABLE_TESTS": True,
                "ENABLE_API_UT": True,
                "ENABLE_DAEMON_UT": True,
                "ENABLE_BT": True,
                "ENABLE_SCT": True,
            }
        )
