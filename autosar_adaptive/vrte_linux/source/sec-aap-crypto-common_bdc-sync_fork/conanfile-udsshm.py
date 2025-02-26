from conanfile_base import ConanCryptoUdsShmBase
from pathlib import Path


class ConanCryptoUdsShm(ConanCryptoUdsShmBase):
    # this is just to pass pipeline check
    name = "crypto-udsshm"
    assert name == ConanCryptoUdsShmBase.name

    def build(self):
        super().build(
            definitions={
                "ENABLE_API": True,
                "ENABLE_DAEMON": True,
                "ENABLE_TESTS": True, # needed for System Tests
                "ENABLE_UT": False,
                "ENABLE_QT": True, # needed for System Tests
                "ENABLE_SCT": False,
            }
        )

    def package(self):
        """Package all artifacts."""
        # Copy SW binary stuff
        self.copy("*", src=self._bin_dir)
        self.copy(
            pattern=f"deployment-ruleset-{self.name}.yaml",
            dst="integration",
            src="integration",
            keep_path=False,
        )

    def package_info(self):
        super().package_info()
        dsl_dir = Path(self.package_folder, "studioartifacts", "dsls")
        self.user_info.dsls = [str(dsl) for dsl in dsl_dir.glob("*.ecucfgdsl")]
        ftl_dir = Path(self.package_folder, "studioartifacts", "ftls")
        self.user_info.ftl_dir = str(ftl_dir)
