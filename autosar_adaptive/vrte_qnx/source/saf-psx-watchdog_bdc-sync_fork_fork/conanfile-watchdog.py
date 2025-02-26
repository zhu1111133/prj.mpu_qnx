from conans import ConanFile


class SafPsxWatchdogConan(ConanFile):
    name = "vrte-watchdog"
    description = "Simulated watchdog for interface /dev/watchdog."
    license = "scancode-proprietary-license"
    url = "https://bosch-denso-common@dev.azure.com/bosch-denso-common/VRTE-Safety/_git/saf-psx-watchdog"
    revision = "auto"
    author = "VRTESafetyTeam"
    # Settings must relate to ~/.conan/settings.yml and be a subset, are parameterized by the profile
    settings = "os", "arch", "compiler"
    # generators maintained in base class

    # Add vrte base logic
    python_requires = "vrte-conan-base/2.0.0@vrte-ci/stable"
    python_requires_extend = "vrte-conan-base.VRTEBase"

    options = {"safety": [True, False]} 
    default_options = {"safety": False}

    def config_options(self):
        if self.settings.os == "Linux":
            del self.options.safety

    def package(self):
        self.copy(pattern="saf-psx-watchdog/*", src=self._bin_dir, excludes='**/etc/*')
        self.copy(pattern=f"deployment-ruleset-{self.name}.yaml", dst="integration", src="integration", keep_path=False)
