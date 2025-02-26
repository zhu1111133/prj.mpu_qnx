from conans import ConanFile


class ExecManagerConfigConan(ConanFile):
    name = "execution-manager-configuration"
    description = "This package contains the Execution Manager Configuration."
    license = "scancode-proprietary-license"
    url = "https://dev.azure.com/bosch-denso-common/VRTE-Configuration/_git/execution-manager-configuration"
    revision = "auto"
    author = "EXM"

    # Settings must relate to ~/.conan/settings.yml and be a subset, are parameterized by the profile
    settings = "os", "arch", "compiler"
    # generators maintained in base class

    # Add vrte base logic
    python_requires = "vrte-conan-base/1.8.1@vrte-ci/stable"
    python_requires_extend = "vrte-conan-base.VRTEBase"

    options = {"safety": [True, False]}
    default_options = {"safety": False}

    def config_options(self):
        if self.settings.os == "Linux":
            del self.options.safety

    def requirements(self):
        self.requires(f"exm-executionclient-lib/8.2.2@vrte-ci-prj10/stable")

    def package(self):
        """ Conan package method. """
        super().package()
        self.copy(pattern=f"deployment-ruleset-{self.name}.yaml", dst="integration", src="integration", keep_path=False)
