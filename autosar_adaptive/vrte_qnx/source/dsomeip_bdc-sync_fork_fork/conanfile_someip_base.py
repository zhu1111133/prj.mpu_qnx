from typing import Dict, List
from conans import ConanFile

CONAN_USER="vrte-ci-prj10"






class DsomeipBaseConan(ConanFile):
    description = "AUTOSAR SOME/IP implementation"
    license = "scancode-proprietary-license"
    # Have to mention the file here otherwise the conanfile_constants cannot be imported properly
    # in case the package is downloaded from a remote to the local cache
    exports = "conanfile_someip_base.py"
    url = "https://bosch-denso-common@dev.azure.com/bosch-denso-common/VRTE-Communication/_git/dsomeip"

    # Settings must relate to ~/.conan/settings.yml and be a subset, are parameterized by the profile
    settings = "os", "arch", "compiler"
    # generators maintained in base class

    # Add vrte base logic
    python_requires = f"vrte-conan-base/1.8.1@vrte-ci/stable"
    python_requires_extend = "vrte-conan-base.VRTEBase"

    package_version: Dict[str, str] = {
        "core-types": f"core-types/4.1.6@{CONAN_USER}/stable",
        "log-framework-if": f"log-framework-if/5.2.14@{CONAN_USER}/stable",
        "log-framework-core": f"log-framework-core/5.2.14@{CONAN_USER}/stable",
        "log-ecucfg-adaptor": f"log-ecucfg-adaptor/4.1.15@{CONAN_USER}/stable",
        "safe-json-parser-lib": f"safe-json-parser-lib/2.4.4@{CONAN_USER}/stable",
        "googletest-vrte": f"googletest-vrte/1.12.8@{CONAN_USER}/stable",
        "exm-executionclient-lib": f"exm-executionclient-lib/8.2.2@{CONAN_USER}/stable",
        "secoc-lib": f"secoc-lib/7.7.4@{CONAN_USER}/stable",
        "flatcfg-lib": f"flatcfg-lib/5.3.1@{CONAN_USER}/stable",
        "vrte_fs_processor_cli": f"vrte_fs_processor_cli/10.18.5@vrte-ci/stable",
        "com-someip": "com-someip/current@pipeline/build",
        "ctc": f"ctc/1.0.4@{CONAN_USER}/stable",
        "iam-common": f"iam-common/2.9.2@{CONAN_USER}/stable"
    }

    conan_requirements: List[str] = [
        package_version["core-types"],
        package_version["log-framework-if"],
        package_version["log-framework-core"],
        package_version["log-ecucfg-adaptor"],
        package_version["safe-json-parser-lib"]
    ]

    common_bt_requirements: List[str] = [
        package_version["core-types"],
        package_version["log-framework-if"],
        package_version["log-framework-core"],
        package_version["log-ecucfg-adaptor"],
        package_version["safe-json-parser-lib"],
        package_version["exm-executionclient-lib"],
        package_version["secoc-lib"],
        package_version["flatcfg-lib"],
        package_version["ctc"],
        package_version["iam-common"]
    ]

    rts_requirements: List[str] = [
        package_version["core-types"],
        package_version["log-framework-if"],
        package_version["log-framework-core"],
        package_version["log-ecucfg-adaptor"],
        package_version["safe-json-parser-lib"],
        package_version["exm-executionclient-lib"],
        package_version["secoc-lib"],
        package_version["flatcfg-lib"],
        package_version["ctc"]
    ]

    tc8_requirements: List[str] = [
        package_version["core-types"],
        package_version["log-framework-if"],
        package_version["log-framework-core"],
        package_version["log-ecucfg-adaptor"],
        package_version["safe-json-parser-lib"],
        package_version["exm-executionclient-lib"],
        package_version["secoc-lib"],
        package_version["flatcfg-lib"],
        package_version["ctc"],
        package_version["iam-common"]
    ]

    vrte_ut_requirements: List[str] = [
        package_version["core-types"],
        package_version["log-framework-if"],
        package_version["log-framework-core"],
        package_version["log-ecucfg-adaptor"],
        package_version["safe-json-parser-lib"],
        package_version["exm-executionclient-lib"],
        package_version["secoc-lib"],
        package_version["flatcfg-lib"],
        package_version["ctc"]
    ]

    binarytest_requirements: List[str] = [
        package_version["com-someip"],
        package_version["core-types"],
        package_version["log-framework-if"],
        package_version["log-ecucfg-adaptor"],
        package_version["exm-executionclient-lib"],
        package_version["secoc-lib"],
        package_version["flatcfg-lib"],
        package_version["googletest-vrte"],
        package_version["ctc"]
    ]
    unittest_requirements: List[str] = [
        package_version["core-types"],
        package_version["googletest-vrte"],
        package_version["ctc"]
    ]
    rt_runtime_requirements: List[str] = [
        package_version["com-someip"],
        package_version["core-types"],
        package_version["log-framework-if"],
        package_version["log-ecucfg-adaptor"],
        package_version["exm-executionclient-lib"],
        package_version["secoc-lib"],
        package_version["flatcfg-lib"],
        package_version["googletest-vrte"],
        package_version["ctc"]
    ]
    tc8_runtime_requirements: List[str] = [
        package_version["com-someip"],
        package_version["core-types"],
        package_version["log-framework-if"],
        package_version["log-ecucfg-adaptor"],
        package_version["exm-executionclient-lib"],
        package_version["secoc-lib"],
        package_version["flatcfg-lib"],
        package_version["googletest-vrte"],
        package_version["ctc"]
    ]

    def conan_build_requirements(self):
        self.build_requires(self.package_version["googletest-vrte"], force_host_context=True)

    def common_bt_build_requirements(self):
        self.build_requires(self.package_version["googletest-vrte"], force_host_context=True)
        self.build_requires(self.package_version["vrte_fs_processor_cli"])
    
    def rts_build_requirements(self):
        self.build_requires(self.package_version["googletest-vrte"], force_host_context=True)
        self.build_requires(self.package_version["vrte_fs_processor_cli"])

    def tc8_build_requirements(self):
        self.build_requires(self.package_version["googletest-vrte"], force_host_context=True)
        self.build_requires(self.package_version["vrte_fs_processor_cli"])

    def vrte_ut_build_requirements(self):
        self.build_requires(self.package_version["googletest-vrte"], force_host_context=True)
