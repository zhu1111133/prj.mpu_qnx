from conans import ConanFile


class ConanCryptoUdsShmBase(ConanFile):
    name = "crypto-udsshm"
    description = "crypto-udsshm package"
    license = "proprietary"
    url = "https://bosch-denso-common@dev.azure.com/bosch-denso-common/VRTE-Security/_git/sec-aap-crypto-common"
    revision = "auto"
    author = "VRTESecurityTeam"

    # Settings must relate to ~/.conan/settings.yml and be a subset, are parameterized by the profile
    settings = "os", "arch", "compiler"
    # generators maintained in base class

    # Add vrte base logic
    python_requires = "vrte-conan-base/1.2.0@vrte-ci/tools"
    python_requires_extend = "vrte-conan-base.VRTEBase"

    exports = "conanfile_base.py"

    options = {
        "ARA_VERSION": ["ar-21-11"],  # Crypto does not support ar-20-11
        "CERTLIB": ["wolfssl", "openssl"],
        "USE_UCM": [True, False],
    }

    default_options = {
        "ARA_VERSION": "ar-21-11",
        "CERTLIB": "wolfssl",
        "USE_UCM": False,
    }

    def requirements(self):
        self.requires("core-types/1.4.6@vrte-ci-prj4/testing")
        self.requires("flatcfg-lib/4.0.4@vrte-ci-prj4/testing")
        self.requires("wolfssl/1.3.0@vrte-ci-prj4/testing")
        self.requires("exm-executionclient-lib/5.0.11-rc.1@vrte-ci-prj4/testing")
        if self.options.USE_UCM:
            self.requires("ucms-ipc/1.2.0@vrte-ci-prj4/stable")
        # self.requires(f'MachineManifest/[^3.0.0]@vrte-ci-prj4/stable')

    def build_requirements(self):
        self.build_requires(
            "googletest-vrte/1.12.3@vrte-ci-prj4/testing",
            force_host_context=True,
        )
        self.build_requires(
           "flatbuffers/4.0.3@vrte-ci-prj4/testing", force_host_context=True
        )
