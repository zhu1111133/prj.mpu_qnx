""" unit test setup """
# precondition: primary packages are built with conan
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
import glob
import shutil
import os
import sys

from pathlib import Path
from typing import List
from pytatoo.target_test_image import TargetTestImage
from pytatoo.util import Util
from pytatoo.variant_management import VariantManagement
sys.path.append(os.path.dirname(os.path.dirname(
    os.path.dirname(os.path.dirname(__file__)))))
sys.path.append("tests/common/pytatoo")
from conanfile_base import ComCommunicationManagerBase
import pytatoo_common


LOGGER: logging.Logger = logging.getLogger(__name__)

#
# list all conan runtime dependencies needed on the target
#
conan_runtime_dependencies = ComCommunicationManagerBase.utsetup_requirements


# number of parallel unit test executions
num_of_parallel_unit_test_executions = 2

# binaries which shall be ignored
BINS_TO_REMOVE = [
    'ut_to_remove_UT',
]

# libraries which shall be ignored
LIBS_TO_REMOVE = [
    'lib_to_remove.so',
]


def write_uts_files(list_of_unit_tests, dest_test):
    # each num_of_parallel_unit_test_executions-th element is written into the same file
    global num_of_parallel_unit_test_executions
    if (num_of_parallel_unit_test_executions > len(list_of_unit_tests)):
        num_of_parallel_unit_test_executions = len(list_of_unit_tests)

    # initialize values
    string_list = []
    for index in range(0, num_of_parallel_unit_test_executions):
        string_list.append("export uts=\"")

    index = 0
    for elem in list_of_unit_tests:
        string_list[index] = string_list[index] + str(elem) + " "
        index = (index+1) % num_of_parallel_unit_test_executions

    # write the strings into uts files
    for index in range(0, num_of_parallel_unit_test_executions):
        current_file_name = f'uts{index}'
        current_file_path = dest_test/current_file_name
        current_file = None
        current_file = open(current_file_path, 'w')
        current_file.write("%s\"" %
                           (string_list[index][0:len(string_list[index])-1]))
        current_file.close()
        LOGGER.info(current_file_path)


def assemble_test_image_fs_extra_directory(variant_management, test_image_fs_extra_directory):
    """
    todo: write description
    """

    global num_of_parallel_unit_test_executions

    cwd = Path.cwd()

    # copy libs
    pytatoo_common.copy_common_libs(test_image_fs_extra_directory/'lib')

    # copy scripts
    dest_scripts = test_image_fs_extra_directory.joinpath('share', 'test')
    src_scripts = cwd.joinpath("tests", "UTs", "scripts")
    scripts = ["run_ut_batch.sh", "run_all_ut_batches.sh"]
    Util.copy(src_scripts, dest_scripts, scripts)

    # copy UTs
    dest_ut = test_image_fs_extra_directory.joinpath('share', 'test', 'ut')
    unit_tests = glob.glob("_bin/share/tests/UTs/*_UT/bin/FS1/*_UT")

    if not unit_tests:
        raise RuntimeError('No UTs available to test!')

    unit_test_names = []
    for unit_test in unit_tests:
        Util.copy(unit_test, dest_ut)
        unit_test_names.append(unit_test.rsplit("/", 1)[-1])

    # generate batch files "utsX" with UTs for parallel execution and add them
    if len(unit_test_names) <= 12:  # no parallel execution for up to 12 files (developer use case)
        num_of_parallel_unit_test_executions = 1
    LOGGER.info(
        f'num_of_parallel_unit_test_executions = {num_of_parallel_unit_test_executions}')
    dest_test = test_image_fs_extra_directory/'share'/'test'
    write_uts_files(unit_test_names, dest_test)


def main():
    """ main """
    print('com-aap-communication manager unit test setup')
    print('')

    args: argparse.Namespace = Util.parse_arguments()
    # read variant data
    variant_management: VariantManagement = VariantManagement(
        Path(args.profiles_path), args.variant, args.domain)

    cwd = Path.cwd()

    # create folder containing extra files that shall be stored on the target
    test_image_fs_extra_directory: Path = cwd/'_ut_fs_extra'
    Util.create_directory(test_image_fs_extra_directory)

    # construct target test image object
    target_test_image: TargetTestImage = TargetTestImage(
        variant_data=variant_management.variant_data,
        build_artifact_directory=cwd/'_ut_image',
        filesystem_extra_directory=test_image_fs_extra_directory,
        additional_packages=conan_runtime_dependencies,
        tool_base_directory=cwd/'_ut_tools'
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
        # Assemble all artifacts needed for the test execution in ut_dir folder.
        # The ut_dir folder can be mounted in the ut docker-image for
        # manual execution of tests.
        LOGGER.info('assemble test artifacts')

        ut_dir = cwd/'_ut'
        Util.create_directory(ut_dir)

        # copy UT test execution entry point script
        Util.copy(cwd.joinpath('tests', 'UTs', 'pytatoo'), ut_dir)
        # copy common pytest fixtures
        Util.copy(cwd.joinpath('tests', 'conftest.py'), ut_dir)

        # extract the images produced by JSPL to ut_dir
        target_test_image.copy_target_image_files(ut_dir)

        # qemu_config.json for QEMU startup - FS1 only
        Util.copy(cwd/'tests'/'UTs'/'scripts', ut_dir /
                  'qemu_cfg', ['qemu_config_FS1.json'])


if __name__ == '__main__':
    main()
