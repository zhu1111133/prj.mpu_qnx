""" swe test framework setup """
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

from pathlib import Path
from asyncio.log import logger
from pytatoo.target_test_image import TargetTestImage
from pytatoo.util import Util
from pytatoo.variant_management import VariantManagement

from config import *

# binaries which shall be ignored
BINS_TO_REMOVE = [
    'ut_to_remove_UT',
]
# libraries which shall be ignored
LIBS_TO_REMOVE = [
    'ut_to_remove_UT',
]

# number of parallel unit test executions
num_of_parallel_unit_test_executions = 4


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
        logger.info(current_file_path)


# Search for files via pattern
#
# \param[in] dir          -- folder to search for files
# \param[in] file_pattern -- pattern used to select files from a given folder
#                            use "**/..." for recursive
# \param[in] exclude_list -- files to exclude
# \return list of files (without excluded ones)
def get_files_via_pattern(dir, file_pattern, exclude_list):
    logger.info("Searching folder: %s for %s", str(dir), file_pattern)
    files = dir.glob(file_pattern)
    files_filtered = []
    # check if files shall be ignored
    for selected_file in files:
        if not selected_file.name in exclude_list:
            if selected_file.is_file():
                files_filtered.append(selected_file)
        else:
            logger.debug("removing from list: %s", str(selected_file))
    return files_filtered


def assemble_test_image_fs_extra_directory_ut(test_config, variant_management, test_image_fs_extra_directory):
    print("#################################### UT ### UT")

    cwd = Path.cwd()
    # copy UTs with needed libs to test_image_fs_extra_directory
    source_bin = cwd/'_bin'
    source_tests = cwd/'tests'
    ut_binaires_folder = cwd/'_bin/share/test/bin'
    ctc_lib_folder = cwd/'_swe/_tools/core-types/tests/UT_lib/'

    # libs (i.e. libctchota.so)
    dest_lib = test_image_fs_extra_directory/'lib'
    Util.create_directory(dest_lib)
    # copy shared library required for _swe/_tools/core-types/tests/UT_lib/libctchota.so
    logger.info("ut folder %s", ctc_lib_folder)
    for ctc_lib in get_files_via_pattern(ctc_lib_folder, '*.so''', LIBS_TO_REMOVE):
        Util.copy(ctc_lib, dest_lib)

    # UTs
    dest_ut = test_image_fs_extra_directory/'share'/'test'/'ut'
    list_of_unit_tests = []
    logger.info("copying unit test executables from folder %s",
                ut_binaires_folder)
    for ut_binary in get_files_via_pattern(ut_binaires_folder, '*_UT''', BINS_TO_REMOVE):
        list_of_unit_tests.append(ut_binary.name)
        Util.copy(ut_binary, dest_ut)
    # generate batch files "utsX" with UTs for parallel execution and add them
    if len(list_of_unit_tests) <= 12:  # no parallel execution for up to 12 files (developer use case)
        num_of_parallel_unit_test_executions = 1
    logger.info(
        f'num_of_parallel_unit_test_executions = {num_of_parallel_unit_test_executions}')
    dest_test = test_image_fs_extra_directory/'share'/'test'
    write_uts_files(list_of_unit_tests, dest_test)

    # copy script files
    dest_test = test_image_fs_extra_directory/'share'/'test'
    Util.copy(
        source_tests/'SweTestFramework',
        dest_test,
        ['run_ut_batch.sh', 'run_all_ut_batches.sh']
    )


def assemble_test_image_fs_extra_directory(test_config, variant_management, test_image_fs_extra_directory):
    # dont know the purpose of this script!
    startup_test_sh_source = test_config.PRJDIR/"tests"/"SweTestFramework" / \
        variant_management.variant_data.variant / \
        variant_management.variant_data.domain/"startup_test.sh"
    Util.copy(startup_test_sh_source,
              test_image_fs_extra_directory/"share"/"etc")

    assert (
        isinstance(test_config, bt_config)
        or isinstance(test_config, ct_config)
        or isinstance(test_config, ut_config)
    )
    for source_path, target_path in test_config.files_for_image_assembly.items():
        Util.copy(source_path, target_path)
    if isinstance(test_config, ut_config):
        assemble_test_image_fs_extra_directory_ut(
            test_config, variant_management, test_image_fs_extra_directory
        )


def main():
    """ main """
    args: argparse.Namespace = Util.parse_arguments(
        lambda parser: parser.add_argument(
            "--type", "-t", help="Test type BT, CT or UT", choices=['BT', 'CT', 'UT'], required=True)
    )

    test_config = None
    if args.type == "BT":
        test_config = bt_config()
    elif args.type == "CT":
        test_config = ct_config()
    elif args.type == "UT":
        test_config = ut_config()
    else:
        exit(-1)

    # read variant data
    variant_management: VariantManagement = VariantManagement(
        Path(args.profiles_path), args.variant, args.domain)

    Util.create_directory(test_config.OUTDIR, True)

    # create folder containing extra files that shall be stored on the target
    test_image_fs_extra_directory: Path = test_config.FSEDIR

    # construct target test image object
    target_test_image: TargetTestImage = TargetTestImage(
        variant_data=variant_management.variant_data,
        build_artifact_directory=Path(test_config.OUTDIR/"_image"),
        filesystem_extra_directory=test_image_fs_extra_directory,
        additional_packages=test_config.conan_runtime_dependencies,
        tool_base_directory=Path(test_config.OUTDIR/"_tools")
    )

    if args.command in ['all', 'install']:
        # install tooling
        logger.info('install tooling')
        target_test_image.install()

    if args.command in ['all', 'image', 'image+assembly']:
        # Build the target test image. Everything which needs to
        # be on the qemu target image has to be copied to the
        # test_image_fs_extra_directory after that target_test_image.create()
        # can be called.
        logger.info('build target test image')
        assemble_test_image_fs_extra_directory(
            test_config, variant_management, test_image_fs_extra_directory)
        target_test_image.create()

    if args.command in ['all', 'assembly', 'image+assembly']:
        # Assemble all artifacts needed for the test execution in bt_dir folder.
        # The bt_dir folder can be mounted in the bt docker-image for
        # manual execution of tests.
        logger.info('assemble test artifacts')

        Util.create_directory(test_config.SHRDIR)

        # store variant data for later use in bt_run.py
        variant_management.store(test_config.SHRDIR)

        # extract the images produced by JSPL to bt_dir
        target_test_image.copy_target_image_files(test_config.SHRDIR)

        # copy additional files based on config
        for source_path, target_path in test_config.files_for_script_prep.items():
            Util.copy(source_path, target_path)

        # target info not used here, added for demo purposes
        target_info = variant_management.target_info
        logger.info('os: %s v%s', target_info.operating_system.name,
                    target_info.operating_system.version)
        logger.info('architecture: %s', target_info.architecture)


if __name__ == '__main__':
    main()
