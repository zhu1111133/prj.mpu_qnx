""" Unit test setup """
# precondition: primary packages are built with conan
# ********************************************************************************************************************
# *                                                                                                                  *
# * COPYRIGHT RESERVED, Robert Bosch GmbH, 2022. All rights reserved.                                                *
# * The reproduction, distribution and utilization of this document as well as the communication of its contents to  *
# * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.   *
# * All rights reserved in the event of the grant of a patent, utility model or design.                              *
# *                                                                                                                  *
# ********************************************************************************************************************

import os
import sys
import argparse
from asyncio.log import logger
from pathlib import Path
from asyncio.log import logging
from pytatoo.util import Util
from pytatoo.variants import Variants
from config import ut_config

from pytatoo import SetupUnitTest, TargetImageBuilder, FsLocal

sys.path.append(
    os.path.dirname(os.path.dirname(os.path.dirname(os.path.dirname(__file__))))
)
# binaries which shall be ignored
BINS_TO_REMOVE = [
    "ut_to_remove_UT",
]

# libraries which shall be ignored
LIBS_TO_REMOVE = [
    "lib_to_remove.so",
]

from config import conan_runtime_dependencies  # NOQA

sys.path.append("tests/common/pytatoo")
# import pytatoo_common  # NOQA

LOGGER: logging.Logger = logging.getLogger(__name__)

# list all conan runtime dependencies needed on the target
CONAN_RUNTIME_DEPENDENCIES = conan_runtime_dependencies

# number of parallel unit test executions
num_of_parallel_unit_test_executions = 2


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


class CryptoSetupUnitTests(SetupUnitTest):
    """Setup CryptoUnit Tests"""

    def write_uts_files(self, list_of_unit_tests, dest_test: Path):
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
            current_file.write(
                '%s"' % (string_list[index][0 : len(string_list[index]) - 1])
            )
            current_file.close()
            LOGGER.info(current_file_path)

    def assemble_test_image_fs_extra_directory_ut(
        self, test_config, variants, test_image_fs_extra_directory
    ):
        global num_of_parallel_unit_test_executions
        cwd = Path.cwd()
        # startup file "startup_test.sh"
        startup_test_sh_source = (
            cwd
            / "tests"
            / "SweTestFramework"
            / variants.variant_data.domain
            / "startup_test.sh"
        )
        FsLocal.copy(startup_test_sh_source, test_image_fs_extra_directory / "etc")

        # copy UTs with needed libs to test_image_fs_extra_directory
        source_build = cwd / "_build"
        source_tests = cwd / "tests"

        # libs (i.e. libctchota.so)
        dest_lib = test_image_fs_extra_directory / "lib"
        for lib in get_files_via_pattern(source_build / "lib", "*.so*", LIBS_TO_REMOVE):
            LOGGER.info(lib)
            FsLocal.copy(lib, dest_lib)

        # CTC needs libctchota.so
        ctc_lib = cwd.joinpath(source_build, "tests", "VRTE_UT", "libctchota.so")
        if ctc_lib.exists():
            FsLocal.copy(ctc_lib, dest_lib)

        # UTs
        dest_ut = test_image_fs_extra_directory / "share" / "test" / "ut"
        list_of_unit_tests = []
        # find UT files in any subfolder of VRTE_UT
        for ut_binary in get_files_via_pattern(
            source_build / "tests" / "VRTE_UT", "**/*_UT", BINS_TO_REMOVE
        ):
            list_of_unit_tests.append(ut_binary.name)
            FsLocal.copy(ut_binary, dest_ut)

        # generate batch files "utsX" with UTs for parallel execution and add them
        if (
            len(list_of_unit_tests) <= 12
        ):  # no parallel execution for up to 12 files (developer use case)
            num_of_parallel_unit_test_executions = 1
        LOGGER.info(
            f"num_of_parallel_unit_test_executions = {num_of_parallel_unit_test_executions}"
        )
        dest_test = test_image_fs_extra_directory / "share" / "test"
        self.write_uts_files(list_of_unit_tests, dest_test)

        FsLocal.copy(
            source_tests / "SweTestFramework",
            dest_test,
            ["run_ut_batch.sh", "run_all_ut_batches.sh"],
        )

    def assemble_test_image_fs_extra_directory(
        self, test_config, variants, test_image_fs_extra_directory
    ):
        # dont know the purpose of this startup script!
        startup_test_sh_source = (
            test_config.PRJDIR
            / "tests"
            / "SweTestFramework"
            / variants.variant_data.domain
            / "startup_test.sh"
        )
        FsLocal.copy(
            startup_test_sh_source, test_image_fs_extra_directory / "share" / "etc"
        )

        assert isinstance(test_config, ut_config)
        for source_path, target_path in test_config.files_for_image_assembly.items():
            FsLocal.copy(source_path, target_path)
        if isinstance(test_config, ut_config):
            self.assemble_test_image_fs_extra_directory_ut(
                test_config, variants, test_image_fs_extra_directory
            )

    def execute(self):
        args: argparse.Namespace = Util.parse_arguments()
        test_config = None
        test_config = ut_config()

        # read variant data
        variants: Variants = Variants()
        variants.load_from_profiles_path(
            Path(args.profiles_path), variant=args.variant, domain=args.domain
        )

        FsLocal.create_directory(test_config.OUTDIR, True)

        # create folder containing extra files that shall be stored on the target
        test_image_fs_extra_directory: Path = test_config.FSEDIR

        # construct target test image object
        target_image_builder: TargetImageBuilder = TargetImageBuilder(
            build_artifact_directory=Path(test_config.OUTDIR / "_image"),
            filesystem_extra_directory=test_image_fs_extra_directory,
            additional_packages=test_config.conan_runtime_dependencies,
            tool_base_directory=Path(test_config.OUTDIR / "_tools"),
        )

        if args.command in ["all", "install"]:
            # install tooling
            logger.info("install tooling")
            # target_test_image.install()
            target_image_builder.install()

        if args.command in ["all", "image", "image+assembly"]:
            # Build the target test image. Everything which needs to
            # be on the qemu target image has to be copied to the
            # test_image_fs_extra_directory after that target_test_image.create()
            # can be called.
            logger.info("build target test image")
            self.assemble_test_image_fs_extra_directory(
                test_config, variants, test_image_fs_extra_directory
            )
            target_image_builder.create()
            # Assemble all artifacts needed for the test execution in SHRDIR folder.
            # The SHRDIR folder can be mounted in the bt docker-image for
            # manual execution of tests.
            logger.info("assemble test artifacts")

            FsLocal.create_directory(test_config.SHRDIR)

            # store variant data for later use in swe_run.py
            variants.store(test_config.SHRDIR)

            # extract the images produced by JSPL to SHRDIR
            target_image_builder.copy_target_image_files(test_config.SHRDIR)

            ##########################################
            # Alternative 1: Pytest (without fixtures)
            # Simpler approach
            ##########################################
            # qemu_config.json for QEMU startup
            # pytest test files
            for source_path, target_path in test_config.files_for_script_prep.items():
                FsLocal.copy(source_path, target_path)

            # target info not used here, added for demo purposes
            target_info = variants.variant_data.target_info
            logger.info(
                "os: %s v%s",
                target_info.operating_system.name,
                target_info.operating_system.version,
            )
            logger.info("architecture: %s", target_info.architecture)
            # manual execution of tests.
            cwd = Path.cwd()
            ut_dir = cwd / "_ut"
            FsLocal.create_directory(ut_dir)

            # copy UT test execution entry point script
            FsLocal.copy(cwd / "tests" / "SweTestFramework" / "test_UT.py", ut_dir)

            # extract the images produced by JSPL to ut_dir
            target_image_builder.copy_target_image_files(ut_dir)

            # qemu_config.json for QEMU startup
            FsLocal.copy(
                cwd / "tests" / "SweTestFramework" / "qemu-config.json", ut_dir
            )


if __name__ == "__main__":
    CryptoSetupUnitTests().ara_dev_execute()
