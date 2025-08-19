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

from pytatoo import FsLocal, SetupUnitTest, TargetImageBuilder, Util
import argparse
import sys
from pathlib import Path
from typing import List
from asyncio.log import logger
from pytatoo.target.target_image_builder import TargetImageBuilder
from pytatoo.util import Util
from pytatoo.fs.fs_local import FsLocal
from pytatoo.variants import Variants
from asyncio.log import logging
from conanfile_constants import SecocBaseConan

#CONAN_SETTINGS = Util.dynamic_class_loader('conanfile_constants.SecocBaseConan', Path(__file__).parent.parent.parent.resolve())
#sys.path.append(str(Path.cwd()))

LOGGER: logging.Logger = logging.getLogger(__name__)

# binaries which shall be ignored
BINS_TO_REMOVE = [
    "ut_to_remove_UT",
]

# libraries which shall be ignored
LIBS_TO_REMOVE = [
    "lib_to_remove.so",
]


# import pytatoo_common  # NOQA

# list all conan runtime dependencies needed on the target

# number of parallel unit test executions
num_of_parallel_unit_test_executions = 1

class SecOCSetupUnitTests(SetupUnitTest):
    """Setup SecOC Unit Tests"""

    def get_files_via_pattern(self, dir, file_pattern, exclude_list):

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


    def write_uts_files(self, list_of_unit_tests, dest_test):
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
            logger.info(current_file_path)

    def assemble_test_image_fs_extra_directory_ut(self,  test_image_fs_extra_directory):
        print("#################################### UT ### UT")

        cwd = Path.cwd()
        # copy UTs with needed libs to test_image_fs_extra_directory
        source_bin = cwd / "_bin"
        source_tests = cwd / "tests"
        ut_binaires_folder = cwd / "_bin/share/test/bin"
        ctc_lib_folder = cwd / "_swe/_tools/core-types/tests/UT_lib/"

        # libs (i.e. libctchota.so)
        dest_lib = test_image_fs_extra_directory / "lib"
        FsLocal.create_directory(dest_lib)
        # copy shared library required for _swe/_tools/core-types/tests/UT_lib/libctchota.so
        logger.info("ut folder %s", ctc_lib_folder)
        for ctc_lib in self.get_files_via_pattern(ctc_lib_folder, "*.so" "", LIBS_TO_REMOVE):
            FsLocal.copy(ctc_lib, dest_lib)

        # UTs
        dest_ut = test_image_fs_extra_directory / "share" / "test" / "ut"
        list_of_unit_tests = []
        logger.info("copying unit test executables from folder %s",
                    ut_binaires_folder)
        for ut_binary in self.get_files_via_pattern(
            ut_binaires_folder, "*_UT" "", BINS_TO_REMOVE
        ):
            list_of_unit_tests.append(ut_binary.name)
            FsLocal.copy(ut_binary, dest_ut)
        # generate batch files "utsX" with UTs for parallel execution and add them
        if (
            len(list_of_unit_tests) <= 12
        ):  # no parallel execution for up to 12 files (developer use case)
            num_of_parallel_unit_test_executions = 1
        logger.info(
            f"num_of_parallel_unit_test_executions = {num_of_parallel_unit_test_executions}"
        )
        dest_test = test_image_fs_extra_directory / "share" / "test"
        self.write_uts_files(list_of_unit_tests, dest_test)

        # copy script files
        dest_test = test_image_fs_extra_directory / "share" / "test"
        FsLocal.copy(
            source_tests / "VRTE_UT/scripts",
            dest_test,
            ["run_ut_batch.sh", "run_all_ut_batches.sh"],
        )

    def assemble_test_image_fs_extra_directory(
        self, test_image_fs_extra_directory
    ):
        # dont know the purpose of this startup script!
        startup_test_sh_source = self.paths.cwd.joinpath('tests','TestFramework',
            self.variant_data.domain, 'startup_test.sh')
        # Prepare files and folders using pytatoo framework.
        FsLocal.copy(startup_test_sh_source, test_image_fs_extra_directory / "share" / "etc")
        FsLocal.copy(self.paths.cwd.joinpath('_bin', 'lib'), test_image_fs_extra_directory.joinpath('_bin'))
        FsLocal.copy(self.paths.cwd.joinpath('_bin', 'share'), test_image_fs_extra_directory.joinpath('_bin'))

        self.assemble_test_image_fs_extra_directory_ut(test_image_fs_extra_directory)

    def execute(self):

        # Create folder containing extra files that shall be stored on the target.
        test_image_fs_extra_directory: Path = self.paths.cwd.joinpath('_ut_fs_extra')
        FsLocal.create_directory(test_image_fs_extra_directory)


        # construct target test image object
        target_image_builder: TargetImageBuilder = TargetImageBuilder(
            build_artifact_directory=self.paths.cwd.joinpath('_ut_image'),
            filesystem_extra_directory=test_image_fs_extra_directory,
            additional_packages=SecocBaseConan.unittest_runtime_dependencies,
            tool_base_directory=self.paths.cwd.joinpath('_ut_tools')
        )

        if self.arguments.get_argument('command') in ['all', 'install']:
            # install tooling
            logger.info("install tooling")
            # target_test_image.install()
            target_image_builder.install()

        if self.arguments.get_argument('command') in ['all', 'image', 'image+assembly']:
            # Build the target test image. Everything which needs to
            # be on the qemu target image has to be copied to the
            # test_image_fs_extra_directory after that target_test_image.create()
            # can be called.
            self.assemble_test_image_fs_extra_directory(test_image_fs_extra_directory)
            target_image_builder.create()
            
        if self.arguments.get_argument('command') in ['all', 'assembly', 'image+assembly']:
            # Assemble all artifacts needed for the test execution in bt_dir folder.
            # The bt_dir folder can be mounted in the bt docker-image for
            # manual execution of tests.
            logger.info("assemble test artifacts")

            # extract the images produced by JSPL to ut_test_executable_path            
            target_image_builder.copy_target_image_files(self.paths.unit_test_executable_path)

            ##########################################
            # Alternative 1: Pytest (without fixtures)
            # Simpler approach
            ##########################################
            # qemu_config.json for QEMU startup
            # pytest test files
            FsLocal.copy(self.paths.cwd.joinpath('tests', 'VRTE_UT', 'scripts', 'qemu-config.json'), self.paths.unit_test_executable_path)
            FsLocal.copy(self.paths.cwd.joinpath('tests', 'TestFramework','test_UT.py'), self.paths.unit_test_executable_path)
            FsLocal.copy(self.paths.cwd.joinpath('tests', 'TestFramework','ut_run.py'), self.paths.unit_test_executable_path)

            # target info not used here, added for demo purposes
            target_info = self.variant_data.target_info
            LOGGER.info('OS: %s v%s', target_info.operating_system.name, target_info.operating_system.version)
            LOGGER.info('Architecture: %s', target_info.architecture)


if __name__ == "__main__":
    SecOCSetupUnitTests().ara_dev_execute()
