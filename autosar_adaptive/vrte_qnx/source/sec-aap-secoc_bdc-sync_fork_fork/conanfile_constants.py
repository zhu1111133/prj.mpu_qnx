from typing import List, Dict
from conans import ConanFile

"""
Module containing constants that are common for all Conan packages related to a single sw package.
All related packages shall use the same settings and options so that the same variant data can
be used for resolving the right variant of the package.
"""

CONAN_USER = "vrte-ci"
SETTINGS = "os", "arch", "compiler"
exports = "conanfile_constants.py"

OPTIONS = {"safety": [True, False]}
DEFAULT_OPTIONS = {"safety": False}

PYTHON_REQUIRES = "vrte-conan-base/2.0.0@vrte-ci/stable"
PYTHON_REQUIRES_EXTEND = "vrte-conan-base.VRTEBase"

SW_PACKAGE_NAME = "secoc-lib"

description = (
    "Central recipe file that includes dependencies for all secoc-lib packages"
)

class SecocBaseConan(ConanFile):
    revision = "auto"
    author = "VRTESecurityTeam"
    license = "scancode-proprietary-license"
    url = "https://bosch-denso-common@dev.azure.com/bosch-denso-common/VRTE-Security/_git/sec-aap-secoc"

    # All pkg versions needed by prod SW bins & tests
    package_version: Dict[str, str] = {
        "core-types": f'{"core-types/4.1.6@vrte-ci-prj10/stable"}',
        "crypto-api": f'{"crypto-api/9.4.3@vrte-ci-prj10/stable"}',
        "crypto-daemon": f'{"crypto-daemon/9.4.3@vrte-ci-prj10/stable"}',
        "log-framework": f'{"log-framework-if/5.2.14@vrte-ci-prj10/stable"}',
        "flatcfg": f'{"flatcfg-lib/5.3.1@vrte-ci-prj10/stable"}',
        "flatbuffers": f'{"flatbuffers/4.2.1@vrte-ci-prj10/stable"}',
        "log-dsl": f'{"log-ecucfg-adaptor/4.1.15@vrte-ci-prj10/stable"}',
        "googletest-vrte": f'{"googletest-vrte/1.12.8@vrte-ci-prj10/stable"}',
        "ctc": f'{"ctc/1.0.4@vrte-ci-prj10/stable"}',
    }

    # Prod SW bin requirements
    conan_requirements: List[str] = [
        package_version["core-types"],
        package_version["crypto-api"],
        package_version["flatcfg"],
        package_version["log-framework"]
    ]

    # Prod SW bin build-requirements
    conan_build_requirements: List[str] = [
        package_version["ctc"],
        package_version["flatbuffers"],
        package_version["googletest-vrte"],
        package_version["log-dsl"]
    ]

    # Test run-time requirements
    conan_runtime_dependencies: List[str] = [
        package_version["core-types"],
        package_version["googletest-vrte"],
        package_version["log-framework"]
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
    comptest_runtime_dependencies.append(package_version["crypto-api"])

    # Binary Tests
    # Compile-time requirements
    binarytest_requirements: List[str] = conan_requirements.copy()
    binarytest_requirements.append(package_version["crypto-daemon"])
    binarytest_build_requirement: List[str] = conan_build_requirements.copy()
    # Run-time requirements
    binarytest_runtime_dependencies = conan_runtime_dependencies.copy()
    binarytest_runtime_dependencies.append(package_version["crypto-daemon"])
    binarytest_runtime_dependencies.append(package_version["crypto-api"])


# mapping for ara-dev
unittest_runtime_dependencies = SecocBaseConan.unittest_runtime_dependencies
comptest_runtime_dependencies = SecocBaseConan.comptest_runtime_dependencies
binarytest_runtime_dependencies = SecocBaseConan.binarytest_runtime_dependencies
