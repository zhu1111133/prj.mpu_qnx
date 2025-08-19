# Module containing constants that are common for all Conan packages related to a single sw package.
# All related packages shall use the same settings and options so that the same variant data can
# be used for resolving the right variant of the package.
from typing import List, Dict

def get_unittest_runtime_requirements_for_aradev(variant_data):
    """ Returns the runtime requirements for the unit tests based on the variant data.

    For details on the variant data structure see:
    https://docs.platform.ara.bosch-cloudia.com/develop/VRTE-Infrastructure/xaap-common-lib/develop-vrte/doc/userguide.html#xaap_common_lib.variantmanagement.datamodel.VariantData

    Args:
        variant_data (xaap_common_lib.variantmanagement.datamodel.VariantData): The variant data structure.

    Raises:
        RuntimeError: Raised on not supported operating systems.

    Returns:
        List[str]: The list of runtime requirements.
    """
    if variant_data.target_info.operating_system.name.lower() == 'linux':
        return unittest_runtime_dependencies + unittest_runtime_dependencies_linux_only
    elif variant_data.target_info.operating_system.name.lower() == 'neutrino':
        return unittest_runtime_dependencies
    else:
        raise RuntimeError(f"Unsupported operating system: {variant_data.target_info.operating_system.name}")


def get_comptest_runtime_requirements_for_aradev(variant_data):
    """ Returns the runtime requirements for the component tests based on the variant data.

    For details on the variant data structure see:
    https://docs.platform.ara.bosch-cloudia.com/develop/VRTE-Infrastructure/xaap-common-lib/develop-vrte/doc/userguide.html#xaap_common_lib.variantmanagement.datamodel.VariantData

    Args:
        variant_data (xaap_common_lib.variantmanagement.datamodel.VariantData): The variant data structure.

    Raises:
        RuntimeError: Raised on not supported operating systems.

    Returns:
        List[str]: The list of runtime requirements.
    """
    if variant_data.target_info.operating_system.name.lower() == 'linux':
        return comptest_runtime_dependencies + comptest_runtime_dependencies_linux_only
    elif variant_data.target_info.operating_system.name.lower() == 'neutrino':
        return comptest_runtime_dependencies
    else:
        raise RuntimeError(f"Unsupported operating system: {variant_data.target_info.operating_system.name}")


def get_binarytest_runtime_requirements_for_aradev(variant_data):
    """ Returns the runtime requirements for the binary tests based on the variant data.

    For details on the variant data structure see:
    https://docs.platform.ara.bosch-cloudia.com/develop/VRTE-Infrastructure/xaap-common-lib/develop-vrte/doc/userguide.html#xaap_common_lib.variantmanagement.datamodel.VariantData

    Args:
        variant_data (xaap_common_lib.variantmanagement.datamodel.VariantData): The variant data structure.

    Raises:
        RuntimeError: Raised on not supported operating systems.

    Returns:
        List[str]: The list of runtime requirements.
    """
    if variant_data.target_info.operating_system.name.lower() == 'linux':
        return binarytest_runtime_dependencies + binarytest_runtime_dependencies_linux_only
    elif variant_data.target_info.operating_system.name.lower() == 'neutrino':
        return binarytest_runtime_dependencies + binarytest_runtime_dependencies_qnx_only
    else:
        raise RuntimeError(f"Unsupported operating system: {variant_data.target_info.operating_system.name}")
    
CONAN_USER = "vrte-ci"

package_version: Dict[str, str] = {
    "com-communication-manager" : f"com-communication-manager/11.3.3@vrte-ci-prj10/stable", 
    "core-types" : f"core-types/4.1.6@vrte-ci-prj10/stable",
    "exm-executionclient-lib" : f"exm-executionclient-lib/8.2.2@vrte-ci-prj10/stable",
    "exm-processstate-client-lib" : f"exm-processstate-client-lib/8.2.2@vrte-ci-prj10/stable",
    "exm-stateclient-lib" : f"exm-stateclient-lib/8.2.2@vrte-ci-prj10/stable",
    "flatcfg-lib" : f"flatcfg-lib/5.3.1@vrte-ci-prj10/stable",
    "log-dlt-daemon" : f"log-dlt-daemon/5.0.20@vrte-ci-prj10/stable",
    "log-dlt-qnxsystem" : f"log-dlt-qnxsystem/5.0.20@vrte-ci-prj10/stable",
    "log-dlt-system" : f"log-dlt-system/5.0.20@vrte-ci-prj10/stable", 
    "log-framework-if" : f"log-framework-if/5.2.14@vrte-ci-prj10/stable", 
    "saf-tester-daemon" : f"saf-tester-daemon/2.2.1@vrte-ci-prj10/stable",
    "vrte-watchdog" : f"vrte-watchdog/0.3.7@vrte-ci-prj10/stable",
    # Build requires
    "googletest-vrte" : f"googletest-vrte/1.12.8@vrte-ci-prj10/stable",
    "flatbuffers" : f"flatbuffers/4.2.1@vrte-ci-prj10/stable",
    "log-ecucfg-adaptor" : f"log-ecucfg-adaptor/4.1.15@vrte-ci-prj10/stable",
    "pipc-sa" : f"pipc-sa/3.4.3@vrte-ci-prj10/stable",
    "vrte_fs_processor_cli" : f"vrte_fs_processor_cli/10.18.5@vrte-ci/stable",
    "ctc" : f"ctc/1.0.4@vrte-ci-prj10/stable",
    # Relevant for local tests only. Azure pipeline is not impacted due to yocto-devtools dependency.
    # Activate below line and upgrade to latest package if yocto tools are needed. (e.g, compiler sanitizer)
    # "yocto-devtools" : f"yocto-devtools/3.8.0-202304b3@vrte-ci/tools",
}

daemon_requirements: List[str] = [
    package_version["com-communication-manager"],
    package_version["core-types"],
    package_version["exm-executionclient-lib"],
    package_version["exm-processstate-client-lib"],
    package_version["exm-stateclient-lib"],
    package_version["flatcfg-lib"],
    package_version["log-ecucfg-adaptor"],
    package_version["log-framework-if"],
    package_version["pipc-sa"],
    package_version["vrte_fs_processor_cli"],
]

lib_requirements: List[str] = [
    package_version["core-types"],
    package_version["flatcfg-lib"],
    package_version["log-framework-if"],
    package_version["pipc-sa"],
    package_version["vrte_fs_processor_cli"],
]

recovery_lib_requirements: List[str] = [
    package_version["com-communication-manager"],
    package_version["core-types"],
    package_version["exm-stateclient-lib"],
    package_version["exm-executionclient-lib"],
    package_version["flatcfg-lib"],
    package_version["log-framework-if"],
]

unittest_requirements: List[str] = daemon_requirements.copy()
unittest_runtime_dependencies: List[str] = [
    package_version["core-types"],
    package_version["exm-stateclient-lib"],
    package_version["exm-executionclient-lib"],
    package_version["googletest-vrte"],
    package_version["ctc"],
]

# str: conan package name
# bool: force_host_context value of conan build
build_ut_test_requirements: Dict[str, bool] = {
    package_version["googletest-vrte"]: True,
    package_version["ctc"]: True,
    package_version["flatbuffers"]: True,
    package_version["vrte_fs_processor_cli"]: False,
}

build_ct_bt_test_requirements: Dict[str, bool] = {
    package_version["googletest-vrte"]: True,
    package_version["flatbuffers"]: True,
    package_version["vrte_fs_processor_cli"]: False,
}

# str: conan package name
# bool: force_host_context value of conan build
sw_build_requirements: Dict[str, bool] = {
    package_version["flatbuffers"]: True,
    package_version["vrte_fs_processor_cli"]: False,
}

unittest_runtime_dependencies_linux_only : List[str] = []
# unittest_runtime_dependencies_linux_only.append(package_version["yocto-devtools"])

comptest_requirements: List[str] = daemon_requirements.copy()
comptest_runtime_dependencies: List[str] = daemon_requirements.copy()
comptest_runtime_dependencies.append(package_version["googletest-vrte"])

comptest_runtime_dependencies_linux_only : List[str] = []
# comptest_runtime_dependencies_linux_only.append(package_version["yocto-devtools"])

binarytest_requirements: List[str] = daemon_requirements.copy()
binarytest_requirements.append(package_version["saf-tester-daemon"])

binarytest_runtime_dependencies: List[str] = binarytest_requirements.copy()
binarytest_runtime_dependencies.append(package_version["log-dlt-daemon"])

binarytest_runtime_dependencies_linux_only: List[str] = []
binarytest_runtime_dependencies_linux_only.append(package_version["log-dlt-system"])
# binarytest_runtime_dependencies_linux_only.append(package_version["yocto-devtools"])

binarytest_runtime_dependencies_qnx_only: List[str] = []
binarytest_runtime_dependencies_qnx_only.append(package_version["vrte-watchdog"])
binarytest_runtime_dependencies_qnx_only.append(package_version["log-dlt-qnxsystem"])
