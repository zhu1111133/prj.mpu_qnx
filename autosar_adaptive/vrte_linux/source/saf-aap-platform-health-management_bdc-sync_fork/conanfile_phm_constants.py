# Module containing constants that are common for all Conan packages related to a single sw package.
# All related packages shall use the same settings and options so that the same variant data can
# be used for resolving the right variant of the package.

from typing import List, Dict
from conans import ConanFile

class PhmBaseConan(ConanFile):
    CONAN_USER = "vrte-ci"
    
    description = "Central recipe file that includes dependencies for all PHM packages"
    license = "proprietary"
    url = "https://bosch-denso-common@dev.azure.com/bosch-denso-common/VRTE-Safety/_git/saf-aap-platform-health-management"
    revision = "auto"
    author = "VRTESafetyTeam"
    # Have to mention the file here otherwise the conanfile_constants cannot be imported properly
    # in case the package is downloaded from a remote to the local cache
    exports = "conanfile_phm_constants.py"

    settings = "os", "arch", "compiler"

    python_requires = f"vrte-conan-base/1.2.0@{CONAN_USER}/tools"
    python_requires_extend = "vrte-conan-base.VRTEBase"

    options = {"ARA_VERSION" : ["ar-21-11"] }
    default_options = {"ARA_VERSION" : "ar-21-11"}

    package_version: Dict[str, str] = {
        "com-communication-manager" : "com-communication-manager/7.1.1-rc.1@vrte-ci-prj4/testing",
        "core-types" : "core-types/1.4.6@vrte-ci-prj4/testing", 
        "execution-manager-configuration" : "execution-manager-configuration/4.0.2-rc.1@vrte-ci-prj4/testing",
        "exm-executionclient-lib" : "exm-executionclient-lib/5.0.11-rc.1@vrte-ci-prj4/testing",
        "exm-stateclient-lib" : "exm-stateclient-lib/5.0.11-rc.1@vrte-ci-prj4/testing",
        "flatcfg-lib" : "flatcfg-lib/4.0.4@vrte-ci-prj4/testing",
        "log-dlt-daemon" : "log-dlt-daemon/4.0.8-rc.1@vrte-ci-prj4/testing",
        "log-dlt-qnxsystem" : "log-dlt-qnxsystem/4.0.8-rc.1@vrte-ci-prj4/prerelease",
        "log-dlt-system" : "log-dlt-system/4.0.5@vrte-ci-prj4/stable",
        "log-framework-if" : "log-framework-if/4.0.9-rc.1@vrte-ci-prj4/testing",
        "saf-tester-daemon" : "saf-tester-daemon/2.0.3@vrte-ci-prj4/testing",
        "vrte-watchdog" : "vrte-watchdog/0.2.0@vrte-ci-prj4/stable",
        # Build requires
        "googletest-vrte" : f"googletest-vrte/1.12.3@vrte-ci-prj4/testing",
        "flatbuffers" : f"flatbuffers/4.0.3@vrte-ci-prj4/testing"
        # Relevant for local tests only. Azure pipeline is not impacted due to yocto-devtools dependency.
        # Activate below line and upgrade to latest package if yocto tools are needed. (e.g, compiler sanitizer)
        # "yocto-devtools" : f"yocto-devtools/3.8.0-202304b3@{CONAN_USER}/tools"
    }

    daemon_requirements: List[str] = [
        package_version["com-communication-manager"],
        package_version["core-types"],
        package_version["exm-executionclient-lib"],
        package_version["exm-stateclient-lib"],
        package_version["flatcfg-lib"],
        package_version["log-framework-if"]
    ]

    lib_requirements: List[str] = [
        package_version["core-types"],
        package_version["flatcfg-lib"],
        package_version["log-framework-if"]
    ]

    recovery_lib_requirements: List[str] = [
        package_version["com-communication-manager"],
        package_version["core-types"],
        package_version["exm-stateclient-lib"],
        package_version["flatcfg-lib"],
        package_version["log-framework-if"]
    ]

    unittest_requirements: List[str] = daemon_requirements.copy()
    unittest_runtime_dependencies: List[str] = [
        package_version["core-types"],
        package_version["googletest-vrte"]
    ]

    unittest_runtime_dependencies_linux_only : List[str] = []
    # unittest_runtime_dependencies_linux_only.append(package_version["yocto-devtools"])

    comptest_requirements: List[str] = daemon_requirements.copy()
    comptest_runtime_dependencies: List[str] = daemon_requirements.copy()
    comptest_runtime_dependencies.append(package_version["execution-manager-configuration"])
    comptest_runtime_dependencies.append(package_version["googletest-vrte"])

    comptest_runtime_dependencies_linux_only : List[str] = []
    # comptest_runtime_dependencies_linux_only.append(package_version["yocto-devtools"])

    binarytest_requirements: List[str] = daemon_requirements.copy()
    binarytest_requirements.append(package_version["saf-tester-daemon"])

    binarytest_runtime_dependencies: List[str] = binarytest_requirements.copy()
    binarytest_runtime_dependencies.append(package_version["execution-manager-configuration"])
    binarytest_runtime_dependencies.append(package_version["log-dlt-daemon"])

    binarytest_runtime_dependencies_linux_only: List[str] = []
    binarytest_runtime_dependencies_linux_only.append(package_version["log-dlt-system"])
    # binarytest_runtime_dependencies_linux_only.append(package_version["yocto-devtools"])

    binarytest_runtime_dependencies_qnx_only: List[str] = []
    binarytest_runtime_dependencies_qnx_only.append(package_version["vrte-watchdog"])
    binarytest_runtime_dependencies_qnx_only.append(package_version["log-dlt-qnxsystem"])

    def build_requirements(self):
        self.build_requires(self.package_version["googletest-vrte"], force_host_context=True)
        self.build_requires(self.package_version["flatbuffers"], force_host_context=True)
