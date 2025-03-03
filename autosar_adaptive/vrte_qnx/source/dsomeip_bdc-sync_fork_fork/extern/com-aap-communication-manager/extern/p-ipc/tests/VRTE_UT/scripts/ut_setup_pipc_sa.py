""" Unit test setup """
# precondition: primary packages are build with conan
# ********************************************************************************************************************
# *                                                                                                                  *
# * COPYRIGHT RESERVED, Robert Bosch GmbH and ETAS GmbH, 2023. All rights reserved.                                  *
# * The reproduction, distribution and utilization of this document as well as the communication of its contents to  *
# * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.   *
# * All rights reserved in the event of the grant of a patent, utility model or design.                              *
# *                                                                                                                  *
# ********************************************************************************************************************

import argparse
import logging
import glob
import sys
import os
from pathlib import Path
from typing import List

from pytatoo.target.target_image_builder import TargetImageBuilder
from pytatoo.fs.fs_local import FsLocal
from pytatoo.util import Util
from pytatoo.variants import Variants
from pytatoo import SetupUnitTest

sys.path.append(str(Path(__file__).resolve().parent.parent.parent.parent))
from conanfile_base_pipc import PipcBase  # NOQA


logging.basicConfig(level=logging.DEBUG)
LOGGER: logging.Logger = logging.getLogger(__name__)

# list all conan runtime dependencies needed on the target
conan_runtime_dependencies: List[str] = PipcBase.unittest_runtime_dependencies_pipc_sa

# number of parallel unit test executions
num_of_parallel_unit_test_executions = 6


class PipcSetupUnitTests(SetupUnitTest):

    def write_uts_files(self, list_of_unit_tests: List[str], dest_test: Path):
        """Create files with batches of UTs at 'dest_test' based on 'list_of_unit_tests'

        This function creates files called 'uts<index>' at the location 'dest_test' for
        parallel execution later on. Those files contain a batch of UTs each, based on the provided
        'list_of_unit_tests'. The UTs are split into 'num_of_parallel_unit_test_executions' batches.

        :param list_of_unit_tests: List of strings with the UT names.
        :param dest_test: Location to put the generated UT batches.
        """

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
                '%s"' % (string_list[index][0: len(string_list[index]) - 1])
            )
            current_file.close()
            LOGGER.info(current_file_path)

    def assemble_test_image_fs_extra_directory(
        self, variants: Variants, test_image_fs_extra_directory: Path
    ):
        """
        Copy all necessary test artifacts to the 'test_image_fs_extra_directory'.
        This includes but is not limited to scripts, binaries, libraries, keystores and so forth.
        """

        global num_of_parallel_unit_test_executions

        cwd = self.paths.cwd

        # copy libs
        FsLocal.copy(
            cwd / "_bin" / "lib", test_image_fs_extra_directory /
            "lib", ["libpipc.so"]
        )

        ctc_lib: Path = cwd / "_bin" / "tests" / "VRTE_UT" / "lib" / "libctchota.so"
        if ctc_lib.exists():
            FsLocal.copy(ctc_lib, test_image_fs_extra_directory / "lib")

        # copy scripts
        FsLocal.copy(
            cwd / "tests" / "VRTE_UT" / "scripts",
            test_image_fs_extra_directory / "tests" / "VRTE_UT",
            ["run_ut_batch.sh", "run_all_ut_batches.sh"],
        )

        # copy UTs
        dest_ut = test_image_fs_extra_directory.joinpath("tests", "VRTE_UT")
        unit_tests = glob.glob("_bin/tests/VRTE_UT/*_UT/*_UT")
        unit_test_names: List[str] = []
        for unit_test in unit_tests:
            FsLocal.copy(unit_test, dest_ut)
            unit_test_names.append(unit_test.rsplit("/", 1)[-1])

        # generate batch files "utsX" with UTs for parallel execution and add them
        if (
            len(unit_test_names) <= 12
        ):  # no parallel execution for up to 12 files (developer use case)
            num_of_parallel_unit_test_executions = 1
        LOGGER.info(
            f"num_of_parallel_unit_test_executions = {num_of_parallel_unit_test_executions}"
        )
        dest_test = test_image_fs_extra_directory / "tests" / "VRTE_UT"
        self.write_uts_files(unit_test_names, dest_test)

    def execute(self):
        """
        Overload of base execute() with necessary steps.
        """

        cwd = self.paths.cwd

        args: argparse.Namespace = Util.parse_arguments_setup()
        # read variant data
        variants: Variants = Variants()
        variants.load_from_profiles_path(
            profiles_path=cwd.joinpath(args.profiles_path),
            variant=args.variant,
            domain=args.domain,
        )

        # create folder containing extra files that shall be stored on the target
        test_image_fs_extra_directory: Path = cwd / "_ut_fs_extra"
        FsLocal.create_directory(test_image_fs_extra_directory)

        # construct target test image object
        target_image_builder: TargetImageBuilder = TargetImageBuilder(
            build_artifact_directory=cwd / "_ut_image",
            filesystem_extra_directory=test_image_fs_extra_directory,
            additional_packages=conan_runtime_dependencies,
            tool_base_directory=cwd / "_ut_tools",
        )

        if args.command in ["all", "install"]:
            # install tooling
            LOGGER.info("install tooling")
            target_image_builder.install()

        if args.command in ["all", "image", "image+assembly"]:
            # Build the target test image. Everything which needs to
            # be on the qemu target image has to be copied to the
            # test_image_fs_extra_directory after that target_image_builder.create()
            # can be called.
            LOGGER.info("build target test image")
            self.assemble_test_image_fs_extra_directory(
                variants, test_image_fs_extra_directory)
            target_image_builder.create()

        if args.command in ["all", "assembly", "image+assembly"]:
            # Assemble all artifacts needed for the test execution in ut_dir folder.
            # The test_dir folder can be mounted in the ut docker-image for
            # manual execution of tests.
            LOGGER.info("assemble test artifacts")

            test_dir = cwd / "_ut"
            FsLocal.create_directory(test_dir)

            # store variant data for later use
            variants.store(test_dir)

            # extract the images produced by JSPL to ut_dir
            target_image_builder.copy_target_image_files(test_dir)

            # copy qemu_config.json and pytest test file
            FsLocal.copy(
                cwd / "tests" / "VRTE_UT" / "scripts",
                test_dir,
                ["qemu_config_FS1.json", "test_UTs.py"],
            )

            # copy  pytest fixtures
            FsLocal.copy(cwd / "tests", test_dir, ["conftest.py"])


if __name__ == "__main__":
    PipcSetupUnitTests().ara_dev_execute()
