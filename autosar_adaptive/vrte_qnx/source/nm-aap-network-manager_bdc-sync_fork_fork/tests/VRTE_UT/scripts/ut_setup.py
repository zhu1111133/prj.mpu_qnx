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
import shutil
import sys
import os
from pathlib import Path
from typing import List
from pytatoo.target.target_image_builder import TargetImageBuilder
from pytatoo.util import Util
from pytatoo.variants import Variants
from pytatoo.fs.fs_local import FsLocal
from pytatoo.test.setup_ut import SetupUnitTest
sys.path.append(os.path.dirname(os.path.dirname(os.path.dirname(os.path.dirname(__file__)))))
from conan_requirements import *


LOGGER: logging.Logger = logging.getLogger(__name__)


#
# list all conan runtime dependencies needed on the target
#
conan_runtime_dependencies: List[str] = [
    core_types_requirement,
    ctc_requirement,
    googletest_vrte_requirement,
]

# number of parallel unit test executions
num_of_parallel_unit_test_executions = 4

# binaries which shall be ignored
BINS_TO_REMOVE = [
    'ut_to_remove_UT',
]

# libraries which shall be ignored
LIBS_TO_REMOVE = [
    'lib_to_remove.so',
]

class NmSetupUnitTests(SetupUnitTest):
    """ Setup unit tests implementation. """

    ## Search for files via pattern
    #
    # \param[in] dir          -- folder to search for files
    # \param[in] file_pattern -- pattern used to select files from a given folder
    #                            use "**/..." for recursive
    # \param[in] exclude_list -- files to exclude
    # \return list of files (without excluded ones)
    def __get_files_via_pattern( self, dir, file_pattern, exclude_list ):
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


    def __write_uts_files(self, list_of_unit_tests, dest_test):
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
            index = (index+1)%num_of_parallel_unit_test_executions

        # write the strings into uts files
        for index in range(0, num_of_parallel_unit_test_executions):
            current_file_name = f'uts{index}'
            current_file_path = dest_test/current_file_name
            current_file = None
            current_file = open(current_file_path,'w')
            current_file.write("%s\""%(string_list[index][0:len(string_list[index])-1]))
            current_file.close()
            LOGGER.info(current_file_path)


    def __assemble_test_image_fs_extra_directory(self, test_image_fs_extra_directory):
        global num_of_parallel_unit_test_executions

        cwd = self.paths.cwd

        # startup file "startup_test.sh"
        startup_test_sh_source = cwd/'tests'/'VRTE_UT'/'scripts'/self._variants.variant_data.domain/'startup_test.sh'
        FsLocal.copy(startup_test_sh_source, test_image_fs_extra_directory/'etc')

        # copy VRTE_UT with needed libs to test_image_fs_extra_directory
        source_build = cwd.joinpath('_build')
        source_tests = cwd.joinpath('tests')

        # libctchota.so
        dest_lib = test_image_fs_extra_directory/'lib'
        ctc_lib = cwd/'_build'/'tests'/'VRTE_UT'/'libctchota.so'
        if ctc_lib.exists():
            FsLocal.copy(ctc_lib, dest_lib)
        else:
            LOGGER.info("not found libctchota.so.")

        # VRTE_UT
        dest_ut = test_image_fs_extra_directory/'share'/'test'/'ut'
        list_of_unit_tests = []
        for ut_binary in self.__get_files_via_pattern( source_build / 'tests'/'VRTE_UT', '*/*_UT', BINS_TO_REMOVE ):
            list_of_unit_tests.append(ut_binary.name)
            FsLocal.copy(ut_binary, dest_ut)
        LOGGER.info(f"Unit test list: {list_of_unit_tests}")
        # add further files needed ...

        # generate batch files "utsX" with VRTE_UT for parallel execution and add them
        if len(list_of_unit_tests) <= 12: # no parallel execution for up to 12 files (developer use case)
            num_of_parallel_unit_test_executions = 1
        LOGGER.info(f'num_of_parallel_unit_test_executions = {num_of_parallel_unit_test_executions}')
        dest_test = test_image_fs_extra_directory/'share'/'test'
        self.__write_uts_files(list_of_unit_tests, dest_test)

        FsLocal.copy(
            source_tests/'VRTE_UT'/'scripts',
            dest_test,
            ['run_ut_batch.sh', 'run_all_ut_batches.sh']
        )

    def execute(self):
        """ Setup method. """

        cwd = self.paths.cwd

        # create folder containing extra files that shall be stored on the target
        test_image_fs_extra_directory: Path = cwd/'_ut_fs_extra'
        FsLocal.create_directory(test_image_fs_extra_directory)

        # construct target test image object
        target_image_builder: TargetImageBuilder = TargetImageBuilder(
            build_artifact_directory=cwd/'_ut_image',
            filesystem_extra_directory=test_image_fs_extra_directory,
            additional_packages=conan_runtime_dependencies,
            tool_base_directory=cwd/'_ut_tools'
        )

        if self.arguments.get_argument('command') in ['all', 'install']:
            # install tooling
            LOGGER.info('install tooling')
            target_image_builder.install()

        if self.arguments.get_argument('command') in ['all', 'image', 'image+assembly']:
            # Build the target test image. Everything which needs to
            # be on the qemu target image has to be copied to the
            # test_image_fs_extra_directory after that target_image_builder.create()
            # can be called.
            LOGGER.info('build target test image')
            self.__assemble_test_image_fs_extra_directory(test_image_fs_extra_directory)
            target_image_builder.create()

        if self.arguments.get_argument('command') in ['all', 'assembly', 'image+assembly']:
            # Assemble all artifacts needed for the test execution in ut_dir folder.
            # The ut_dir folder can be mounted in the ut docker-image for
            # manual execution of tests.
            LOGGER.info('assemble test artifacts')

            ut_dir = cwd/'_ut'
            FsLocal.create_directory(ut_dir)

            # store variant data for later use in ut_run.py
            self._variants.store(ut_dir)

            # copy UT test execution entry point script
            FsLocal.copy(cwd/'tests'/'VRTE_UT'/'scripts'/'ut_run.py', ut_dir)

            # extract the images produced by JSPL to ut_dir
            target_image_builder.copy_target_image_files(ut_dir)

            # qemu_config.json for QEMU startup
            FsLocal.copy(cwd/'tests'/'VRTE_UT'/'scripts'/'qemu_config_FS1.json', ut_dir)

            # copy common pytest fixtures
            FsLocal.copy(cwd.joinpath('tests', 'conftest.py'), ut_dir)

if __name__ == '__main__':
    LOGGER.info('nm-network-manager unit test')
    LOGGER.info('')

    NmSetupUnitTests().ara_dev_execute()
