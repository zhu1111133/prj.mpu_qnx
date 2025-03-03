# @copyright (c) 2024 ETAS GmbH . All rights reserved.
"""The unit test setup script.

    Precondition: Primary packages are build with Conan.

    HINT: There are some HINT comments in the code, please watch out for them and change accordingly.
"""


import argparse
import logging
import shutil
from pathlib import Path
from typing import List
from pytatoo.target.target_image_builder import TargetImageBuilder
from pytatoo.util import Util
from pytatoo.variants import Variants
from pytatoo.fs.fs_local import FsLocal
from pytatoo import FsLocal, SetupUnitTest, TargetImageBuilder, Util

CONAN_SETTINGS = Util.dynamic_class_loader('conan_settings.ConanIAMSettings', Path(__file__).parent.parent.parent.resolve())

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
num_of_parallel_unit_test_executions = 1

class IamSetupUnitTests(SetupUnitTest):
    """Setup unit tests implementation."""
    def get_files_via_pattern(self, dir, file_pattern, exclude_list):
        LOGGER.info("Searching folder: %s for %s", str(dir), file_pattern)
        files = dir.glob(file_pattern)
        files_filtered = []
        # check if files shall be ignored
        for selected_file in files:
            if selected_file.name not in exclude_list:
                if selected_file.is_file():
                    files_filtered.append(selected_file)
            else:
                LOGGER.debug("removing from list: %s", str(selected_file))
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
            current_file.write('%s"' % (string_list[index][: len(string_list[index]) - 1]))
            current_file.close()
            LOGGER.info(current_file_path)


    def assemble_test_image_fs_extra_directory_ut(
        self, test_image_fs_extra_directory
    ):
        global num_of_parallel_unit_test_executions

        cwd = Path.cwd()

        # copy UTs with needed libs to test_image_fs_extra_directory
        source_build = cwd / "_build"
        source_tests = cwd / "tests"

        # libs (i.e. libctchota.so)
        dest_lib = test_image_fs_extra_directory / "lib"
        for lib in self.get_files_via_pattern(source_build / "lib", "*.so", LIBS_TO_REMOVE):
            LOGGER.info(lib)
            FsLocal.copy(lib, dest_lib)

        # UTs
        dest_ut = test_image_fs_extra_directory / "share" / "test" / "ut"
        list_of_unit_tests = []
        # find UT files in any subfolder of VRTE_UT
        for ut_binary in self.get_files_via_pattern(
            source_build / "bin" , "**/*UT", BINS_TO_REMOVE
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
            source_tests / "VRTE_UT/scripts",
            dest_test,
            ["run_ut_batch.sh", "run_all_ut_batches.sh"],
        )


    def assemble_test_image_fs_extra_directory(
        self, test_image_fs_extra_directory
    ):
        # dont know the purpose of this startup script!
        startup_test_sh_source = self.paths.cwd.joinpath('tests', 'VRTE_UT', 'scripts',
            self.variant_data.domain, 'startup_test.sh')
        FsLocal.copy(startup_test_sh_source, test_image_fs_extra_directory / "share" / "etc")
        FsLocal.copy(self.paths.cwd.joinpath('_build', 'bin'), test_image_fs_extra_directory.joinpath('_bin'))

        self.assemble_test_image_fs_extra_directory_ut(test_image_fs_extra_directory)
        

    def execute(self):
        """Setup method."""

        # Create folder containing extra files that shall be stored on the target.
        test_image_fs_extra_directory: Path = self.paths.cwd.joinpath('_ut_fs_extra')
        FsLocal.create_directory(test_image_fs_extra_directory)

        # Construct target test image object using pytatoo framework.
        target_image_builder: TargetImageBuilder = TargetImageBuilder(
            build_artifact_directory=self.paths.cwd.joinpath('_ut_image'),
            filesystem_extra_directory=test_image_fs_extra_directory,
            additional_packages=CONAN_SETTINGS.unittest_runtime_dependencies,
            tool_base_directory=self.paths.cwd.joinpath('_ut_tools')
        )

        if self.arguments.get_argument('command') in ['all', 'install']:
            # install tooling
            LOGGER.info("install tooling")
            target_image_builder.install()

        if self.arguments.get_argument('command') in ['all', 'image', 'image+assembly']:
            # Build the target test image. Everything which needs to
            # be on the qemu target image has to be copied to the
            # test_image_fs_extra_directory after that target_test_image.create()
            # can be called.
            LOGGER.info("build target test image")
            self.assemble_test_image_fs_extra_directory(test_image_fs_extra_directory)
            target_image_builder.create()

        if self.arguments.get_argument('command') in ['all', 'assembly', 'image+assembly']:            
            # Assemble all artifacts needed for the test execution in SHRDIR folder.
            # The SHRDIR folder can be mounted in the bt docker-image for
            # manual execution of tests.
            LOGGER.info("assemble test artifacts")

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

if __name__ == '__main__':
    IamSetupUnitTests().ara_dev_execute()
