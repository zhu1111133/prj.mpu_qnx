#!/usr/bin/env python3
# =====================================================================================
# C O P Y R I G H T
# -------------------------------------------------------------------------------------
# (c) [2023] Robert Bosch GmbH and DENSO CORPORATION. All rights reserved.
#
# The reproduction, distribution and utilization of this file as
# well as the communication of its contents to others without express
# authorization is prohibited. Offenders will be held liable for the
# payment of damages. All rights reserved in the event of the grant
# of a patent, utility model or design.
# =====================================================================================

from pathlib import Path
import logging
import json
from funtatoo import globals as cfg
from funtatoo.utils import get_target_info
from funtatoo.exceptions import UnknownOSError
from pytatoo.fs.fs_local import FsLocal
from typing import TextIO, List, Optional
from pytatoo.fs.paths import Paths
# from pytatoo.cli.arguments import Arguments
# from pytatoo.variants import VariantData, Variants
from pytatoo.variant_management import VariantData, VariantManagement
import subprocess
import shlex

LOGGER: logging.Logger = logging.getLogger(__name__)
additional_packages: List[str] = None

def global_hook():
    # Image creation
    root_dir = Path.cwd()

    # Test artifacts
    with open(root_dir.joinpath("tests", "funtatoo.json"), encoding="utf-8") as config_file:
        test_configs = json.load(config_file)

    target_info = get_target_info()
    if target_info.domain == "VRTEonQNX":
        additional_packages = test_configs["qnx_specific_dependencies"]
    elif target_info.domain == "VRTEonLinux":
        print ("ahaha: Linux recognize")
        print ("ahaha: Linux recognize: ", test_configs["linux_specific_dependencies"])
        additional_packages = test_configs["linux_specific_dependencies"]
        print ("ahaha2: Linux recognize: ", additional_packages)
    else:
        logging.error(
            "target domain name doesn't match with VRTEonQNX or VRTEonLinux"
        )
        raise UnknownOSError("Unknown operating system")
    return additional_packages

# Ref: https://dev.azure.com/bosch-denso-common/VRTE-Infrastructure/_git/pytatoo?path=/pytatoo/target/target_image_builder.py&version=GT2.0.2&_a=contents
def __install_additional_packages(additional_packages):
    """ Install additional conan packages that should end up on the target. """
    # First create a temp directory.
    FsLocal.create_directory('_tmp', True)
    file_handle: TextIO
    conanfile_path = Path('_tmp').joinpath('conanfile_jspl_additional.txt')
    with open(conanfile_path, 'w', encoding='UTF-8') as file_handle:
        file_handle.write('[requires]\n')
        print ("ahaha 3: ", additional_packages)
        file_handle.write('\n'.join(additional_packages))

    LOGGER.info('Install additional conan packages from: %s', conanfile_path)
    cwd: Path = Path.cwd()
    tool_base_directory: Optional[Path] = None
    if tool_base_directory is None:
        tool_base_directory = cwd.joinpath('_tools', 'target_test_image')
    __tool_base_directory: Path = tool_base_directory
    __variant_data: VariantData = VariantManagement.variant_data()
    command: str = f'conan install {conanfile_path} --update --generator deploy --install-folder {__tool_base_directory} ' \
        f'-pr:b=default -pr:h {__variant_data.path_domain_profile} -pr:h {__variant_data.path_build_profile}'
    LOGGER.info('Running command: %s', command)
    subprocess.check_output(shlex.split(command))   # nosec B603:subprocess_without_shell_equals_true

def main():
    """main"""

    additional_packages = global_hook()
    __install_additional_packages(additional_packages)


if __name__ == "__main__":
    main()
