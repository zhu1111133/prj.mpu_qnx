""" Component test setup """
# precondition: primary packages are build with conan
# ********************************************************************************************************************
# *                                                                                                                  *
# * COPYRIGHT RESERVED, Robert Bosch GmbH, 2022. All rights reserved.                                                *
# * The reproduction, distribution and utilization of this document as well as the communication of its contents to  *
# * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.   *
# * All rights reserved in the event of the grant of a patent, utility model or design.                              *
# *                                                                                                                  *
# ********************************************************************************************************************

import argparse
import logging
import shutil
from pathlib import Path
from typing import List
from pytatoo.target_test_image import TargetTestImage
from pytatoo.util import Util
from pytatoo.variant_management import VariantManagement
import os
import sys
sys.path.append(os.path.dirname(os.path.dirname(os.path.dirname(os.path.dirname(__file__)))))
from conan_requirements import *

LOGGER: logging.Logger = logging.getLogger(__name__)


#
# list all conan runtime dependencies needed on the target
#
conan_runtime_dependencies: List[str] = [
    core_types_requirement,
    com_communication_manager_requirement,
    log_framework_if_requirement,
    exm_executionclient_lib_requirement,
    flatcfg_lib_requirement,
    googletest_vrte_requirement,
    safe_json_parser_lib_requirement,
]

# binaries which shall be ignored
BINS_TO_REMOVE = [
    'ct_to_remove_CT',
]

# libraries which shall be ignored
LIBS_TO_REMOVE = [
    'lib_to_remove.so',
]


## Search for files via pattern
#
# \param[in] dir          -- folder to search for files
# \param[in] file_pattern -- pattern used to select files from a given folder
#                            use "**/..." for recursive
# \param[in] exclude_list -- files to exclude
# \return list of files (without excluded ones)
def get_files_via_pattern( dir, file_pattern, exclude_list ):
    LOGGER.info( "Searching folder: %s for %s", str( dir ), file_pattern )
    files = dir.glob( file_pattern )
    files_filtered = []
    # check if files shall be ignored
    for selected_file in files:
        if not selected_file.name in exclude_list:
            if selected_file.is_file():
                files_filtered.append( selected_file )
        else:
            LOGGER.debug( "removing from list: %s", str( selected_file ) )
    return files_filtered


def assemble_test_image_fs_extra_directory(variant_management, test_image_fs_extra_directory):
    cwd = Path.cwd()

    # starup file "startup_test.sh"
    startup_test_sh_source = cwd/'tests'/'CTs'/'scripts'/ \
        variant_management.variant_data.variant/ \
        variant_management.variant_data.domain/'startup_test.sh'
    Util.copy(startup_test_sh_source, test_image_fs_extra_directory/'etc')

    shell_settings_sh_source = cwd/'tests'/'CTs'/'scripts'/ \
        variant_management.variant_data.variant / \
        variant_management.variant_data.domain/'shell_settings.sh'
    Util.copy(shell_settings_sh_source, test_image_fs_extra_directory/'etc')

    # copy CTs with needed libs to test_image_fs_extra_directory
    source_build = cwd.joinpath('_build')
    source_bin = cwd.joinpath('_bin')
    source_tests = cwd.joinpath('tests')
    source_tool = cwd.joinpath('_ct_tools')

    # libs (i.e. libctchota.so)
    dest_lib = test_image_fs_extra_directory/'lib'
    for lib in get_files_via_pattern( source_build / 'lib', '*.so', LIBS_TO_REMOVE ):
        LOGGER.info( lib )
        Util.copy(lib, dest_lib)

    # CTs
    Util.copy(
        cwd/'_bin'/'share'/'tests'/'CTs',
        test_image_fs_extra_directory/'share'/'tests',
    )


def main():
    """ main """
    print('nm-network-manager component test')
    print('')

    args: argparse.Namespace = Util.parse_arguments()
    # read variant data
    variant_management: VariantManagement = VariantManagement(
        Path(args.profiles_path), args.variant, args.domain)

    cwd = Path.cwd()

    # create folder containing extra files that shall be stored on the target
    test_image_fs_extra_directory: Path = cwd/'_ct_fs_extra'
    Util.create_directory(test_image_fs_extra_directory)

    # construct target test image object
    target_test_image: TargetTestImage = TargetTestImage(
        variant_data=variant_management.variant_data,
        build_artifact_directory=cwd/'_ct_image',
        filesystem_extra_directory=test_image_fs_extra_directory,
        additional_packages=conan_runtime_dependencies,
        tool_base_directory=cwd/'_ct_tools'
    )

    if args.command in ['all', 'install']:
        # install tooling
        LOGGER.info('install tooling')
        target_test_image.install()

    if args.command in ['all', 'image', 'image+assembly']:
        # Build the target test image. Everything which needs to
        # be on the qemu target image has to be copied to the
        # test_image_fs_extra_directory after that target_test_image.create()
        # can be called.
        LOGGER.info('build target test image')
        assemble_test_image_fs_extra_directory(
            variant_management, test_image_fs_extra_directory)
        target_test_image.create()

    if args.command in ['all', 'assembly', 'image+assembly']:
        # Assemble all artifacts needed for the test execution in test_dir folder.
        # The test_dir folder can be mounted in the ct docker-image for
        # manual execution of tests.
        LOGGER.info('assemble test artifacts')

        test_dir = cwd/'_ct'
        Util.create_directory(test_dir)

        # store variant data for later use in ct_run.py
        variant_management.store(test_dir)

        # extract the images produced by JSPL to test_dir
        target_test_image.copy_target_image_files(test_dir)

        # QEMU config jsons for QEMU startup - FS1 
        Util.copy(cwd/'tests'/'CTs'/'scripts', test_dir/'qemu_cfg', ["qemu_config_FS1.json"])

        # copy common pytest fixtures
        Util.copy(cwd.joinpath('tests', 'conftest.py'), test_dir)

        # pytest test files
        Util.copy(cwd.joinpath('tests', 'CTs', 'pytatoo'), test_dir)

    # target info not used here, added for demo purposes
    target_info = variant_management.target_info
    LOGGER.info('os: %s v%s', target_info.operating_system.name,
                target_info.operating_system.version)
    LOGGER.info('architecture: %s', target_info.architecture)


if __name__ == '__main__':
    main()
