from conanfile_base import ConanCryptoBase
from pathlib import Path


class ConanCryptoApi(ConanCryptoBase):
    # this is just to pass pipeline check
    name = "crypto-api"

    def build(self):
        super().build(
            definitions={
                "ENABLE_API": True,
            }
        )

    def requirements(self):
        for requiredpackage in self.lib_requirements:
            self.requires(requiredpackage)

    def package(self):
        """Package all artifacts."""
        # Copy SW binary stuff
        self.copy("include/*", src=self._bin_dir)
        self.copy("lib/*", src=self._bin_dir)
        self.copy("share/*", src=self._bin_dir)
        self.copy("studioartifacts/*", src=self._bin_dir)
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
