# Module containing constants that are common for all Conan packages related to a single sw package.
# All related packages shall use the same settings and options so that the same variant data can
# be used for resolving the right variant of the package.

from typing import List, Dict
from conans import ConanFile

CONAN_USER="vrte-ci-prj10"

class ComCommunicationManagerBase(ConanFile):
    url = "https://bosch-denso-common@dev.azure.com/bosch-denso-common/VRTE-Communication/_git/com-aap-communication-manager"
    revision = "auto"
    author = "COM"

    # Have to mention the file here otherwise the conanfile_constants cannot be imported properly
    # in case the package is downloaded from a remote to the local cache
    exports = "conanfile_base_com.py"

    settings = "os", "arch", "compiler"

    # Add vrte base logic
    python_requires = f"vrte-conan-base/2.0.0@vrte-ci/stable"
    python_requires_extend = "vrte-conan-base.VRTEBase"

    options = {
        "ARA_VERSION" : ["ar-21-11"],
        "safety": [True, False]
        }

    default_options = {
        "ARA_VERSION" : "ar-21-11",
        "safety": False
    }

    package_version: Dict[str, str] = {
        "core-types" : f"core-types/4.1.6@{CONAN_USER}/stable",
        "log-framework-if": f"log-framework-if/5.2.14@{CONAN_USER}/stable",
        "com-someip": f"com-someip/10.1.4@{CONAN_USER}/stable",
        "exm-executionclient-lib" : f"exm-executionclient-lib/8.2.2@{CONAN_USER}/stable",
        "secoc-lib": f"secoc-lib/7.7.4@{CONAN_USER}/stable",
        "flatcfg-lib" : f"flatcfg-lib/5.3.1@{CONAN_USER}/stable",
        "crypto-daemon" : f"crypto-daemon/9.4.3@{CONAN_USER}/stable",
        "iam-common": f"iam-common/2.9.2@{CONAN_USER}/stable",
        # Build requires
        "googletest-vrte" : f"googletest-vrte/1.12.8@{CONAN_USER}/stable",
        "vrte_fs_cli" : f"vrte_fs_processor_cli/10.18.5@vrte-ci/stable",
        "ctc" : f"ctc/1.0.4@{CONAN_USER}/stable"
    }

    com_requirements:List[str]=[
        package_version["com-someip"],
        package_version["core-types"],
        package_version["crypto-daemon"],
        package_version["exm-executionclient-lib"],
        package_version["flatcfg-lib"],
        package_version["log-framework-if"],
        package_version["secoc-lib"],
        package_version["iam-common"],
        package_version["vrte_fs_cli"],
    ]

    unittest_requirements: List[str] = [
        package_version["core-types"],
        package_version["com-someip"],
        package_version["log-framework-if"],
        package_version["secoc-lib"],
        package_version["iam-common"],
    ]

    unittest_runtime_dependencies: List[str] = [
        package_version["core-types"],
        package_version["ctc"],
        package_version["googletest-vrte"],
        package_version["log-framework-if"],
        package_version["iam-common"],
    ]

    comptest_requirements: List[str] = [
        package_version["com-someip"],
        package_version["core-types"],
        package_version["exm-executionclient-lib"],
        package_version["flatcfg-lib"],
        package_version["log-framework-if"],
        package_version["secoc-lib"],
        package_version["iam-common"],
        package_version["vrte_fs_cli"],
    ]

    comptest_runtime_dependencies: List[str] = [
        package_version["com-someip"],
        package_version["core-types"],
        package_version["exm-executionclient-lib"],
        package_version["flatcfg-lib"],
        package_version["googletest-vrte"],
        package_version["log-framework-if"],
        package_version["secoc-lib"],
        package_version["iam-common"],
    ]

    binarytest_requirements: List[str] =[
        package_version["com-someip"],
        package_version["core-types"],
        package_version["crypto-daemon"],
        package_version["exm-executionclient-lib"],
        package_version["flatcfg-lib"],
        package_version["log-framework-if"],
        package_version["secoc-lib"],
        package_version["iam-common"],
        package_version["vrte_fs_cli"],
    ]

    binarytest_runtime_dependencies:List[str] =[
        package_version["com-someip"],
        package_version["core-types"],
        package_version["crypto-daemon"],
        package_version["exm-executionclient-lib"],
        package_version["flatcfg-lib"],
        package_version["googletest-vrte"],
        package_version["log-framework-if"],
        package_version["secoc-lib"],
        package_version["iam-common"],
    ]

    def build_requirements(self):
        self.build_requires(self.package_version["googletest-vrte"], force_host_context=True)
        self.build_requires(self.package_version["ctc"], force_host_context=True)

    def config_options(self):
        if self.settings.os == "Linux":
            del self.options.safety
