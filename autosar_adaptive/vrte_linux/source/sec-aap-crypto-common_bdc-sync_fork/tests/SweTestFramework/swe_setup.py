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
from asyncio.log import logger
from pathlib import Path
from asyncio.log import logging
from pytatoo.target_test_image import TargetTestImage
from pytatoo.util import Util
from pytatoo.variant_management import VariantManagement
from config import bt_config, ct_config, ut_config

LOGGER: logging.Logger = logging.getLogger(__name__)

# binaries which shall be ignored
BINS_TO_REMOVE = [
    "ut_to_remove_UT",
]

# libraries which shall be ignored
LIBS_TO_REMOVE = [
    "lib_to_remove.so",
]

# number of parallel unit test executions
num_of_parallel_unit_test_executions = 4


def get_files_via_pattern(dir, file_pattern, exclude_list):
    logger.info("Searching folder: %s for %s", str(dir), file_pattern)
    files = dir.glob(file_pattern)
    files_filtered = []
    # check if files shall be ignored
    for selected_file in files:
        if selected_file.name not in exclude_list:
            if selected_file.is_file():
                files_filtered.append(selected_file)
        else:
            logger.debug("removing from list: %s", str(selected_file))
    return files_filtered


def write_uts_files(list_of_unit_tests, dest_test):
    # each num_of_parallel_unit_test_executions-th element is written into the same file
    global num_of_parallel_unit_test_executions
    if num_of_parallel_unit_test_executions > len(list_of_unit_tests):
        num_of_parallel_unit_test_executions = len(list_of_unit_tests)

    # initialize values
    string_list = []
    for index in range(0, num_of_parallel_unit_test_executions):
        string_list.append('export uts="')

    index = 0
    for elem in list_of_unit_tests:
        string_list[index] = string_list[index] + str(elem) + " "
        index = (index + 1) % num_of_parallel_unit_test_executions

    # write the strings into uts files
    for index in range(0, num_of_parallel_unit_test_executions):
        current_file_name = f"uts{index}"
        current_file_path = dest_test / current_file_name
        current_file = None
        current_file = open(current_file_path, "w")
        current_file.write('%s"' % (string_list[index][: len(string_list[index]) - 1]))
        current_file.close()
        LOGGER.info(current_file_path)


def assemble_test_image_fs_extra_directory_ut(
    test_config, variant_management, test_image_fs_extra_directory
):
    global num_of_parallel_unit_test_executions

    cwd = Path.cwd()

    # startup file "startup_test.sh"
    startup_test_sh_source = (
        cwd
        / "tests"
        / "SweTestFramework"
        / variant_management.variant_data.variant
        / variant_management.variant_data.domain
        / "startup_test.sh"
    )
    Util.copy(startup_test_sh_source, test_image_fs_extra_directory / "etc")

    # copy UTs with needed libs to test_image_fs_extra_directory
    source_build = cwd / "_build"
    source_tests = cwd / "tests"

    # libs (i.e. libctchota.so)
    dest_lib = test_image_fs_extra_directory / "lib"
    for lib in get_files_via_pattern(source_build / "lib", "*.so", LIBS_TO_REMOVE):
        LOGGER.info(lib)
        Util.copy(lib, dest_lib)

    # CTC needs libctchota.so
    ctc_lib = cwd.joinpath(source_build, "tests", "VRTE_UT", "libctchota.so")
    if ctc_lib.exists():
        Util.copy(ctc_lib, dest_lib)

    # UTs
    dest_ut = test_image_fs_extra_directory / "share" / "test" / "ut"
    list_of_unit_tests = []
    # find UT files in any subfolder of VRTE_UT
    for ut_binary in get_files_via_pattern(
        source_build / "tests" / "VRTE_UT", "**/*_UT", BINS_TO_REMOVE
    ):
        list_of_unit_tests.append(ut_binary.name)
        Util.copy(ut_binary, dest_ut)

    # generate batch files "utsX" with UTs for parallel execution and add them
    if (
        len(list_of_unit_tests) <= 12
    ):  # no parallel execution for up to 12 files (developer use case)
        num_of_parallel_unit_test_executions = 1
    LOGGER.info(
        f"num_of_parallel_unit_test_executions = {num_of_parallel_unit_test_executions}"
    )
    dest_test = test_image_fs_extra_directory / "share" / "test"
    write_uts_files(list_of_unit_tests, dest_test)

    Util.copy(
        source_tests / "SweTestFramework",
        dest_test,
        ["run_ut_batch.sh", "run_all_ut_batches.sh"],
    )


def assemble_test_image_fs_extra_directory(
    test_config, variant_management, test_image_fs_extra_directory
):
    # dont know the purpose of this startup script!
    startup_test_sh_source = (
        test_config.PRJDIR
        / "tests"
        / "SweTestFramework"
        / variant_management.variant_data.variant
        / variant_management.variant_data.domain
        / "startup_test.sh"
    )
    Util.copy(startup_test_sh_source, test_image_fs_extra_directory / "share" / "etc")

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
    """main"""

    args: argparse.Namespace = Util.parse_arguments(
        lambda parser: parser.add_argument(
            "-t",
            "--type",
            help="Test type BT, CT or UT",
            choices=["BT", "CT", "UT"],
            required=True,
        )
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
        Path(args.profiles_path), args.variant, args.domain
    )

    Util.create_directory(test_config.OUTDIR, True)

    # create folder containing extra files that shall be stored on the target
    test_image_fs_extra_directory: Path = test_config.FSEDIR

    # construct target test image object
    target_test_image: TargetTestImage = TargetTestImage(
        variant_data=variant_management.variant_data,
        build_artifact_directory=Path(test_config.OUTDIR / "_image"),
        filesystem_extra_directory=test_image_fs_extra_directory,
        additional_packages=test_config.conan_runtime_dependencies,
        tool_base_directory=Path(test_config.OUTDIR / "_tools"),
    )

    if args.command in ["all", "install"]:
        # install tooling
        logger.info("install tooling")
        target_test_image.install()

    if args.command in ["all", "image", "image+assembly"]:
        # Build the target test image. Everything which needs to
        # be on the qemu target image has to be copied to the
        # test_image_fs_extra_directory after that target_test_image.create()
        # can be called.
        logger.info("build target test image")
        assemble_test_image_fs_extra_directory(
            test_config, variant_management, test_image_fs_extra_directory
        )
        target_test_image.create()
        # Assemble all artifacts needed for the test execution in SHRDIR folder.
        # The SHRDIR folder can be mounted in the bt docker-image for
        # manual execution of tests.
        logger.info("assemble test artifacts")

        Util.create_directory(test_config.SHRDIR)

        # store variant data for later use in swe_run.py
        variant_management.store(test_config.SHRDIR)

        # extract the images produced by JSPL to SHRDIR
        target_test_image.copy_target_image_files(test_config.SHRDIR)

        ##########################################
        # Alternative 1: Pytest (without fixtures)
        # Simpler approach
        ##########################################
        # qemu_config.json for QEMU startup
        # pytest test files
        for source_path, target_path in test_config.files_for_script_prep.items():
            Util.copy(source_path, target_path)

        # target info not used here, added for demo purposes
        target_info = variant_management.target_info
        logger.info(
            "os: %s v%s",
            target_info.operating_system.name,
            target_info.operating_system.version,
        )
        logger.info("architecture: %s", target_info.architecture)
        # manual execution of tests.
        cwd = Path.cwd()
        ut_dir = cwd / "_ut"
        Util.create_directory(ut_dir)

        # copy UT test execution entry point script
        Util.copy(cwd / "tests" / "SweTestFramework" / "test_UT.py", ut_dir)

        # extract the images produced by JSPL to ut_dir
        target_test_image.copy_target_image_files(ut_dir)

        # qemu_config.json for QEMU startup
        Util.copy(cwd / "tests" / "SweTestFramework" / "qemu-config.json", ut_dir)


if __name__ == "__main__":
    main()
