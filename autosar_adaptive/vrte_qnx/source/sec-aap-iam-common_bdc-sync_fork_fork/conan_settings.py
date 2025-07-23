from typing import List, Dict
"""IAM general settings file."""

class ConanIAMSettings:
    """Conan settings class."""

    name = "iam-common"
    description = "iam-common package"
    LICENSE = "scancode-proprietary-license"
    URL = "https://bosch-denso-common@dev.azure.com/bosch-denso-common/VRTE-Security/_git/sec-aap-iam-common"
    revision = "auto"
    author = "VRTESecurityTeam"

    CONAN_USER = 'vrte-ci'
    # conan base class requirement
    base_class = f'vrte-conan-base/2.0.0@vrte-ci/stable'

    # All pkg versions needed by prod SW bins & tests
    package_version: Dict[str, str] = {
        "core-types": f"core-types/4.1.6@vrte-ci-prj10/stable",
        "log-framework": f"log-framework-if/5.2.14@vrte-ci-prj10/stable",
        "flatcfg": f"flatcfg-lib/5.3.1@vrte-ci-prj10/stable",
        "flatbuffers": f"flatbuffers/4.2.1@vrte-ci-prj10/stable",
        "googletest-vrte": f"googletest-vrte/1.12.8@vrte-ci-prj10/stable",
        "ctc": f"ctc/1.0.4@vrte-ci-prj10/stable",
        "vrte_fs_process": f"vrte_fs_processor_cli/10.18.5@vrte-ci/stable"
    }

    # conan requirements
    conan_requirements: List[str] = [
        package_version["core-types"],
        package_version["flatcfg"],
        package_version["log-framework"]
    ]

    conan_build_requirements: List[str] = [
        package_version["ctc"],
        package_version["flatbuffers"],
        package_version["googletest-vrte"],
        package_version["vrte_fs_process"]
    ]

    #swe pipeline
    conan_runtime_dependencies: List[str] = [
        package_version["core-types"],
        package_version["googletest-vrte"],
        package_version["flatcfg"],
        package_version["log-framework"],
        package_version["vrte_fs_process"]
    ]

    # Unit Tests
    # Compile-time requirements
    unittest_build_requirement: List[str] = conan_build_requirements.copy()
    unittest_requirements: List[str] = conan_requirements.copy()
    # Run-time requirements
    unittest_runtime_dependencies = conan_runtime_dependencies.copy()
    unittest_runtime_dependencies.append(package_version["ctc"])

    # Component Tests
    # Compile-time requirements
    comptest_requirements: List[str] = conan_requirements.copy()
    comptest_build_requirement: List[str] = conan_build_requirements.copy()
    # Run-time requirements
    comptest_runtime_dependencies = conan_runtime_dependencies.copy()

    # Binary Tests
    # Compile-time requirements
    binarytest_requirements: List[str] = conan_requirements.copy()    
    binarytest_build_requirement: List[str] = conan_build_requirements.copy()
    # Run-time requirements
    binarytest_runtime_dependencies = conan_runtime_dependencies.copy()

    # options
    options = {
            "ARA_VERSION": ['ar-21-11'],
            "safety": [True, False]
            }

    default_options = {
            "ARA_VERSION": "ar-21-11",
            "safety": False
            }

# mapping for ara-dev
unittest_runtime_dependencies = ConanIAMSettings.unittest_runtime_dependencies
comptest_runtime_dependencies = ConanIAMSettings.comptest_runtime_dependencies
binarytest_runtime_dependencies = ConanIAMSettings.binarytest_runtime_dependencies
