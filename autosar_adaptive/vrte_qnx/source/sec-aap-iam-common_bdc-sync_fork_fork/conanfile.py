from conan_settings import ConanIAMSettings
from conans import ConanFile
from pathlib import Path


class ConanIAMConan(ConanFile):
    name = "iam-common"
    assert name == ConanIAMSettings.name
    license = ConanIAMSettings.LICENSE
    url = ConanIAMSettings.URL

    exports = "conan_settings.py"
    # Settings must relate to ~/.conan/settings.yml and be a subset, are parameterized by the profile
    settings = "os", "arch", "compiler"
    # generators maintained in base class

    # Add vrte base logic
    python_requires = ConanIAMSettings.base_class
    python_requires_extend = "vrte-conan-base.VRTEBase"

    options = ConanIAMSettings.options
    default_options = ConanIAMSettings.default_options

    def build(self):
        super().build(
            definitions={
                "ENABLE_TESTS": True, # needed for System Tests
                "ENABLE_UT": False,
                "ENABLE_BT": True, # needed for System Tests
                "ENABLE_CT": False,
            }
        )

    def config_options(self):
        if self.settings.os == "Linux":
            del self.options.safety

    def requirements(self):
        """Load requirements."""
        for requiredpackage in ConanIAMSettings.conan_requirements:
            self.requires(requiredpackage)

    def build_requirements(self):
        """Load build requirements."""
        for requiredbuild in ConanIAMSettings.conan_build_requirements:
            self.test_requires(requiredbuild)

    def package(self):
        """Package all artifacts."""
        # Copy SW binary stuff
        self.copy("*", src=self._bin_dir)
        self.copy("*",src="studioartifacts")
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
        