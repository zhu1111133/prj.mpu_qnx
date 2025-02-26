# Module containing constants that are common for all Conan packages related to a single sw package.
# All related packages shall use the same settings and options so that the same variant data can
# be used for resolving the right variant of the package.

from typing import List, Dict
from conans import ConanFile

CONAN_USER = "vrte-ci-prj10"


class PipcBase(ConanFile):
    revision = "auto"
    author = "COM"
    license = "scancode-proprietary-license"
    url = "https://bosch-denso-common@dev.azure.com/bosch-denso-common/VRTE-Communication/_git/com-aap-communication-manager"

    # Have to mention the file here otherwise the conanfile_constants cannot be imported properly
    # in case the package is downloaded from a remote to the local cache
    exports = "conanfile_base_pipc.py"

    settings = "os", "arch", "compiler"

    # Add vrte base logic
    python_requires = f"vrte-conan-base/1.8.1@vrte-ci/stable"
    python_requires_extend = "vrte-conan-base.VRTEBase"

    options = {
        "PIPC_BUILD_STANDALONE": ["ON", "OFF"],
        "safety": [True, False]
    }

    # We need some workarounds to enable PIPC builds in the pipeline
    # We automatically assume conan build == pipeline build.
    # This treats also local conan builds as "pipeline" builds.
    # If we need to rectify later, take a look into this:
    # https://docs.microsoft.com/en-us/azure/devops/pipelines/build/variables?view=azure-devops&tabs=yaml#build-variables-devops-services

    default_options = {
        "PIPC_BUILD_STANDALONE": "OFF",
        "safety": False
    }

    package_version: Dict[str, str] = {
        # Build requires
        "googletest-vrte": f"googletest-vrte/1.12.8@vrte-ci-prj10/stable",
        "ctc": f"ctc/1.0.4@vrte-ci-prj10/stable",
        "core-types": f"core-types/4.1.6@vrte-ci-prj10/stable",
        "log": f"log-framework-if/5.2.14@vrte-ci-prj10/stable"
    }

    pipc_requirements: List[str] = []

    unittest_requirements: List[str] = []

    unittest_runtime_dependencies: List[str] = [
        package_version["googletest-vrte"],
        package_version["ctc"],
        package_version["core-types"],
        package_version["log"]
    ]

    unittest_runtime_dependencies_pipc_sa: List[str] = [
        package_version["googletest-vrte"],
        package_version["ctc"]
    ]

    comptest_requirements: List[str] = []

    comptest_runtime_dependencies: List[str] = [
        package_version["googletest-vrte"],
        package_version["core-types"],
        package_version["log"]
    ]

    comptest_runtime_dependencies_pipc_sa: List[str] = [
        package_version["googletest-vrte"]
    ]

    binarytest_requirements: List[str] = []

    binarytest_runtime_dependencies: List[str] = [
        package_version["googletest-vrte"],
        package_version["core-types"],
        package_version["log"]
    ]

    binarytest_runtime_dependencies_pipc_sa: List[str] = [
        package_version["googletest-vrte"]
    ]

    def config_options(self):
        if self.settings.os == "Linux":
            del self.options.safety

    def build_requirements(self):
        self.build_requires(self.package_version["googletest-vrte"], force_host_context=True)
        self.build_requires(self.package_version["ctc"], force_host_context=True)

    def download_extra_requirements(self):
        self.requires(self.package_version["core-types"])
        self.requires(self.package_version["log"])
