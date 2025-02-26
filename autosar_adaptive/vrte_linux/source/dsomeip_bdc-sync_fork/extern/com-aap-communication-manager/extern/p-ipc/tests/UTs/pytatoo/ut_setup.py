""" unit test setup """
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
import glob
import shutil
from pathlib import Path
from typing import List
from pytatoo.target_test_image import TargetTestImage
from pytatoo.util import Util
from pytatoo.variant_management import VariantManagement


LOGGER: logging.Logger = logging.getLogger(__name__)

#
# list all conan runtime dependencies needed on the target
#
version = 'latest'
conan_runtime_dependencies: List[str] = [
    # f"core-types/{version}@vrte-ci/baselines" # example runtime dependency
]

# number of parallel unit test executions
num_of_parallel_unit_test_executions = 6

# binaries which shall be ignored
BINS_TO_REMOVE = [
    'ut_to_remove_UT',
]

# libraries which shall be ignored
LIBS_TO_REMOVE = [
    'lib_to_remove.so',
]


def write_uts_files(list_of_unit_tests, dest_test):
    """Create files with batches of UTs at 'dest_test' based on 'list_of_unit_tests'

    This function creates files called 'uts<index>' at the location 'dest_test' for 
    parallel execution later on. Those files contain a batch of UTs each, based on the provided 
    'list_of_unit_tests'. The UTs are split into 'num_of_parallel_unit_test_executions' batches.
    """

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
    """Helper function to assemble everything needed for UT execution

    This helper function is used to copy everything needed for unit test 
    execution. The files and folders are copied to the given location 
    'test_image_fs_extra_directory' (usually _ut_fs_extra). After image creation, 
    the content at 'test_image_fs_extra_directory' will be available at /opt/vrte/ on the target.
    """

    global num_of_parallel_unit_test_executions

    cwd = Path.cwd()

    # copy libs
    dest_lib = test_image_fs_extra_directory.joinpath("lib")
    Util.copy(cwd.joinpath("_bin/lib/libpipc.so"), dest_lib)
    ctc_lib = cwd.joinpath("_bin", "VRTE_UT", "lib", "libctchota.so")
    if ctc_lib.exists():
        Util.copy(ctc_lib, dest_lib)

    # copy scripts
    dest_scripts = test_image_fs_extra_directory.joinpath('share', 'test')
    src_scripts = cwd.joinpath("tests", "UTs", "pytatoo")
    scripts = ["run_ut_batch.sh", "run_all_ut_batches.sh"]
    Util.copy(src_scripts, dest_scripts, scripts)

    # copy UTs
    dest_ut = test_image_fs_extra_directory.joinpath('share', 'test', 'ut')
    unit_tests = glob.glob("_bin/VRTE_UT/*_UT/*_UT")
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
    LOGGER.info("PIPC Unit Test setup\n")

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
        Util.copy(cwd.joinpath('tests', 'UTs',
                  'pytatoo', 'test_UTs.py'), ut_dir)

        # copy common pytest fixtures
        Util.copy(cwd.joinpath('tests', 'conftest.py'), ut_dir)

        # extract the images produced by JSPL to ut_dir
        target_test_image.copy_target_image_files(ut_dir)

        # qemu_config.json for QEMU startup
        Util.copy(cwd.joinpath('tests', 'UTs', 'pytatoo', 'qemu_config_FS1.json'), ut_dir)


if __name__ == '__main__':
    main()
