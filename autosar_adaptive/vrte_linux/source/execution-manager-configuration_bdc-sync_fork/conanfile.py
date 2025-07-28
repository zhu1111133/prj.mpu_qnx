from conans import ConanFile


class ExecManagerConfigConan(ConanFile):
    name = "execution-manager-configuration"
    description = "This package contains the Execution Manager Configuration."
    license = "proprietary"
    url = "https://dev.azure.com/bosch-denso-common/VRTE-Configuration/_git/execution-manager-configuration"
    revision = "auto"
    author = "EXM"

    # Settings must relate to ~/.conan/settings.yml and be a subset, are parameterized by the profile
    settings = "os", "arch", "compiler"
    # generators maintained in base class

    # Add vrte base logic
    python_requires = "vrte-conan-base/1.2.0@vrte-ci/tools"
    python_requires_extend = "vrte-conan-base.VRTEBase"

    options = {}
    default_options = {}

    def requirements(self):
        self.requires(f"exm-executionclient-lib/5.0.11-rc.1@vrte-ci-prj4/testing")

    def package(self):
        """ Conan package method. """
        super().package()
        self.copy(pattern=f"deployment-ruleset-{self.name}.yaml", dst="integration", src="integration", keep_path=False)
