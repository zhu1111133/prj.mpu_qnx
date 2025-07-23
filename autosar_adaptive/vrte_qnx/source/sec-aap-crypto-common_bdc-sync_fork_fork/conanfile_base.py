from conans import ConanFile
from typing import List, Dict


class ConanCryptoBase(ConanFile):
    name = "crypto"
    description = "crypto package"
    license = "scancode-proprietary-license"
    url = "https://bosch-denso-common@dev.azure.com/bosch-denso-common/VRTE-Security/_git/sec-aap-crypto-common"
    revision = "auto"
    author = "VRTESecurityTeam"

    # Settings must relate to ~/.conan/settings.yml and be a subset, are parameterized by the profile
    settings = "os", "arch", "compiler"
    # generators maintained in base class

    # Add vrte base logic
    python_requires = "vrte-conan-base/1.8.1@vrte-ci/stable"
    python_requires_extend = "vrte-conan-base.VRTEBase"

    exports = "conanfile_base.py"

    options = {
        "ARA_VERSION": ["ar-21-11"],  # Crypto does not support ar-20-11
        "CERTLIB": ["wolfssl", "openssl"],
        "USE_UCM": [True, False],
        "safety": [True, False]
    }

    default_options = {
        "ARA_VERSION": "ar-21-11",
        "CERTLIB": "wolfssl",
        "USE_UCM": False,
        "safety": False
    }

    package_version: Dict[str, str] = {
        "core-types": "core-types/4.1.6@vrte-ci-prj10/stable",
        "flatcfg": "flatcfg-lib/5.3.1@vrte-ci-prj10/stable",
        "wolfssl": "wolfssl/2.3.1@vrte-ci-prj10/stable",
        "exm": "exm-executionclient-lib/8.2.2@vrte-ci-prj10/stable",
        "logFramework": "log-framework-if/5.2.14@vrte-ci-prj10/stable",
        "vrte-fs": "vrte_fs_processor_cli/10.18.5@vrte-ci/stable",
    }

    daemon_requirements: List[str] = [
        package_version["core-types"],
        package_version["flatcfg"],
        package_version["wolfssl"],
        package_version["exm"],
        package_version["logFramework"],
        package_version["vrte-fs"],
    ]

    lib_requirements: List[str] = [
        package_version["core-types"],
        package_version["logFramework"],
        package_version["wolfssl"],
        package_version["vrte-fs"],
    ]

    binarytest_requirements: List[str] = daemon_requirements.copy()
    unittest_requirements: List[str] = [
        package_version["core-types"],
        package_version["wolfssl"],
        package_version["flatcfg"],
        package_version["logFramework"],
        package_version["vrte-fs"],
    ]

    comptest_requirements: List[str] = [
        package_version["core-types"],
        package_version["wolfssl"],
        package_version["flatcfg"],
        package_version["logFramework"],
        package_version["vrte-fs"],
    ]

    def config_options(self):
        if self.settings.os == "Linux":
            del self.options.safety

    def build_requirements(self):
        self.build_requires(
            "googletest-vrte/1.12.8@vrte-ci-prj10/stable",
            force_host_context=True,
        )
        self.build_requires(
            "flatbuffers/4.2.1@vrte-ci-prj10/stable", force_host_context=True
        )
        self.build_requires(
            "log-ecucfg-adaptor/4.1.15@vrte-ci-prj10/stable", force_host_context=True
        )
        self.build_requires(
            "ctc/1.0.4@vrte-ci-prj10/stable", force_host_context=True)
