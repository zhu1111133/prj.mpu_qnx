from conanfile_base import ConanCryptoBase
import os


class ConanCryptoDaemon(ConanCryptoBase):
    # this is just to pass pipeline check
    name = "crypto-daemon"

    def build(self):
        super().build(
            definitions={
                "ENABLE_DAEMON": True,
                "ENABLE_API": True,
                "ENABLE_TESTS": True,  # needed for System Tests
                "ENABLE_BT": False,  # needed for System Tests
            }
        )

    def requirements(self):
        for requiredpackage in self.daemon_requirements:
            self.requires(requiredpackage)
        if self.options.USE_UCM:
            self.requires("ucms-ipc/4.7.2@vrte-ci-prj10/stable")

    def package(self):
        """Package all artifacts."""
        # Copy SW binary stuff
        self.copy("crypto_daemon/*", src=self._bin_dir)
        self.copy("share/*", src=self._bin_dir)
        self.copy(
            pattern=f"deployment-ruleset-{self.name}.yaml",
            dst="integration",
            src="integration",
            keep_path=False,
        )

    def package_info(self):
        super().package_info()

        self.cpp_info.bindirs = [os.path.join("crypto_daemon", "bin")]
