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

import logging
import glob
from pathlib import Path
import os
import sys

from pytatoo import SetupUnitTest, TargetImageBuilder, FsLocal

sys.path.append(
    os.path.dirname(os.path.dirname(os.path.dirname(os.path.dirname(__file__))))
)
from conanfile_base_com import ComCommunicationManagerBase  # NOQA

sys.path.append("tests/common/pytatoo")
import pytatoo_common  # NOQA

LOGGER: logging.Logger = logging.getLogger(__name__)

# list all conan runtime dependencies needed on the target
CONAN_RUNTIME_DEPENDENCIES = ComCommunicationManagerBase.unittest_runtime_dependencies

# number of parallel unit test executions
num_of_parallel_unit_test_executions = 2


class ComSetupUnitTests(SetupUnitTest):
    """Setup COM Unit Tests"""

    def __write_uts_files(self, list_of_unit_tests, dest_test: Path):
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

    def __assemble_test_image_fs_extra_directory(self, test_image_fs_extra_directory):
        """
        Copy all necessary test artifacts to the 'test_image_fs_extra_directory'.
        This includes but is not limited to scripts, binaries, libraries, keystores and so forth.
        """

        global num_of_parallel_unit_test_executions

        # copy libs
        pytatoo_common.copy_common_libs(test_image_fs_extra_directory / "lib")

        # copy scripts
        FsLocal.copy(
            self.paths.cwd / "tests" / "VRTE_UT" / "scripts",
            test_image_fs_extra_directory / "share" / "test",
            ["run_ut_batch.sh", "run_all_ut_batches.sh"],
        )

        # copy UTs
        ut_paths = glob.glob("_bin/share/tests/VRTE_UT/*_UT/bin/FS1/*_UT")

        if not ut_paths:
            raise RuntimeError("No UTs available to test!")

        ut_names = []
        for ut_path in ut_paths:
            FsLocal.copy(
                ut_path, test_image_fs_extra_directory / "share" / "test" / "ut"
            )
            ut_names.append(ut_path.rsplit("/", 1)[-1])

        # generate batch files "utsX" with UTs for parallel execution and add them
        if (
            len(ut_names) <= 12
        ):  # no parallel execution for up to 12 files (developer use case)
            num_of_parallel_unit_test_executions = 1
        LOGGER.info(
            f"num_of_parallel_unit_test_executions = {num_of_parallel_unit_test_executions}"
        )
        dest_test = test_image_fs_extra_directory / "share" / "test"
        self.__write_uts_files(ut_names, dest_test)

    def execute(self):
        """Setup method."""

        # create folder containing extra files that shall be stored on the target
        test_image_fs_extra_directory: Path = self.paths.cwd.joinpath("_ut_fs_extra")
        FsLocal.create_directory(test_image_fs_extra_directory)

        # construct target test image object
        target_image_builder: TargetImageBuilder = TargetImageBuilder(
            build_artifact_directory=self.paths.cwd.joinpath("_ut_image"),
            filesystem_extra_directory=test_image_fs_extra_directory,
            additional_packages=CONAN_RUNTIME_DEPENDENCIES,
            tool_base_directory=self.paths.cwd.joinpath("_ut_tools"),
        )

        if self.arguments.get_argument("command") in ["all", "install"]:
            # Use pytatoo to install tooling, i.e. run conan install command.
            LOGGER.info("Install tooling")
            target_image_builder.install()

        if self.arguments.get_argument("command") in ["all", "image", "image+assembly"]:
            # Build the target test image. Everything which needs to
            # be on the qemu target image has to be copied to the
            # test_image_fs_extra_directory after that target_image_builder.create()
            # can be called.
            LOGGER.info("Build target test image")
            self.__assemble_test_image_fs_extra_directory(test_image_fs_extra_directory)
            target_image_builder.create()

        if self.arguments.get_argument("command") in [
            "all",
            "assembly",
            "image+assembly",
        ]:
            # Assemble all artifacts needed for the test execution in ut_dir folder.
            # The test_dir folder can be mounted in the ut docker-image for
            # manual execution of tests.
            LOGGER.info("Assemble test artifacts")

            # extract the images produced by JSPL to test_dir
            target_image_builder.copy_target_image_files(
                self.paths.unit_test_executable_path
            )

            # qemu_config.json for QEMU startup - FS1 only
            FsLocal.copy(
                self.paths.cwd / "tests" / "VRTE_UT" / "scripts",
                self.paths.unit_test_executable_path.joinpath("qemu_cfg"),
                ["qemu_config_FS1.json"],
            )

            # copy pytest fixtures
            FsLocal.copy(self.paths.cwd/"tests"/ "conftest.py", self.paths.unit_test_executable_path)


if __name__ == "__main__":
    ComSetupUnitTests().ara_dev_execute()
