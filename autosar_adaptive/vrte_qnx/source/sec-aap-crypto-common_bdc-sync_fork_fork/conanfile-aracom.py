# aracom build is disabled, till there is a proper solution provided for
# Problem 20589: Cyclic dependency between COM and Crypto for new feature
# After a fix is provided, this pipeline shall be enabled back.

from conans import ConanFile
import os


class CryptoAraComConan(ConanFile):
    name = "crypto-aracom"
    description = "crypto-aracom for the AUTOSAR Adaptive Platform"
    license = "scancode-proprietary-license"
    url = "https://bosch-denso-common@dev.azure.com/bosch-denso-common/VRTE-Security/_git/sec-aap-crypto-common"
    revision = "auto"
    author = "VRTESecurityTeam"

    # Settings must relate to ~/.conan/settings.yml and be a subset, are parameterized by the profile
    settings = "os", "arch", "compiler"
    # generators maintained in base class
    
    USE_UCM=False
    options = {
        "ARA_VERSION": ["ar-21-11"],
        "safety": [True, False]
    }

    default_options = {
        "ARA_VERSION": "ar-21-11",
        "safety": False
    }

    # Add vrte base logic
    python_requires = "vrte-conan-base/1.8.1@vrte-ci/stable"
    python_requires_extend = "vrte-conan-base.VRTEBase"

    def config_options(self):
        if self.settings.os == "Linux":
            del self.options.safety

    def requirements(self):
        self.requires("core-types/4.1.6@vrte-ci-prj10/stable")
        self.requires("flatcfg-lib/5.3.1@vrte-ci-prj10/stable")
        self.requires("wolfssl/2.3.1@vrte-ci-prj10/stable")
        self.requires("exm-executionclient-lib/8.2.2@vrte-ci-prj10/stable")
        if self.USE_UCM:
            self.requires("ucms-ipc/4.7.2@vrte-ci-prj10/stable")


    def build_requirements(self):
        self.build_requires(
            "flatbuffers/4.2.1@vrte-ci-prj10/stable", force_host_context=True
        )
        self.build_requires(
            "googletest-vrte/1.12.8@vrte-ci-prj10/stable",
            force_host_context=True,
        )

    def configure(self):
        pass

    def package(self):
        """Package all artifacts."""
        # Copy SW binary stuff
        self.copy(
            "*", src=self._bin_dir, excludes=("**/test/*", "**/tests/*", "test/*")
        )
        self.copy(
            pattern=f"deployment-ruleset-{self.name}.yaml",
            dst="integration",
            src="integration",
            keep_path=False,
        )
        # Copy test binaries for SYS.4
        # temporary solution until Binary test package is introduced
        self.copy(os.path.join("share", "test", "*"), src=self._bin_dir)

