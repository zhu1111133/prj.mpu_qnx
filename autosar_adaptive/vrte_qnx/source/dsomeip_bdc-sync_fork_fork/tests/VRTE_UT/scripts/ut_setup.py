""" unit test setup """
# precondition: primary packages are build with conan
# =====================================================================================
# C O P Y R I G H T
# -------------------------------------------------------------------------------------
# copyright (c) 2023 Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.

#  The reproduction, distribution and utilization of this file as
#  well as the communication of its contents to others without express
#  authorization is prohibited. Offenders will be held liable for the
#  payment of damages. All rights reserved in the event of the grant
#  of a patent, utility model or design.
# =====================================================================================

import argparse
import logging
import sys
import os
from pathlib import Path
from typing import List
from pytatoo.target import TargetImageBuilder
from pytatoo.util import Util
from pytatoo.fs import FsLocal
from pytatoo.variants import Variants
from pytatoo import SetupUnitTest
sys.path.append(os.path.dirname(os.path.dirname(os.path.dirname(os.path.dirname(__file__)))))
from conanfile_someip_base import DsomeipBaseConan


LOGGER: logging.Logger = logging.getLogger(__name__)
CONAN_USER = 'vrte-ci'





#
# list all conan runtime dependencies needed on the target
#
conan_runtime_dependencies = DsomeipBaseConan.unittest_requirements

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

class ComSomeipSetupUnitTests(SetupUnitTest):
    ## Search for files via pattern
    #
    # \param[in] dir          -- folder to search for files
    # \param[in] file_pattern -- pattern used to select files from a given folder
    #                            use "**/..." for recursive
    # \param[in] exclude_list -- files to exclude
    # \return list of files (without excluded ones)
    def __get_files_via_pattern(self, dir, file_pattern, exclude_list ):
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


    def __assemble_test_image_fs_extra_directory(self, variant_management, test_image_fs_extra_directory):
        global num_of_parallel_unit_test_executions

        cwd = Path.cwd()

        # starup file "startup_test.sh"
        files_path = cwd/'tests'/'VRTE_UT'/'scripts'/variant_management.variant_data.variant/variant_management.variant_data.domain
        files = Path(files_path).glob('*')

        for file in files:
            FsLocal.copy(file, test_image_fs_extra_directory/'etc')

        # copy UTs with needed libs to test_image_fs_extra_directory
        source_build = cwd.joinpath('_build')
        source_tests = cwd.joinpath('tests')

        # libs (i.e. libctchota.so)
        dest_lib = test_image_fs_extra_directory/'lib'
        for lib in self.__get_files_via_pattern( source_build / 'lib', '*.so', LIBS_TO_REMOVE ):
            LOGGER.info( lib )
            FsLocal.copy(lib, dest_lib)

        # UTs
        dest_ut = test_image_fs_extra_directory/'share'/'test'/'ut'
        list_of_unit_tests = []
        for ut_binary in self.__get_files_via_pattern( source_build / 'bin', '*_UT', BINS_TO_REMOVE ):
            list_of_unit_tests.append(ut_binary.name)
            FsLocal.copy(ut_binary, dest_ut)
        LOGGER.info(f"Unit test list: {list_of_unit_tests}")
        # add futher files needed ...

        if len(list_of_unit_tests) == 0:
            raise RuntimeError('No UTs available to test!')

        # generate batch files "utsX" with UTs for parallel execution and add them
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
        print('test-automation-fc-blueprint unit test example')
        print('')

        args: argparse.Namespace = Util.parse_arguments()
        # read variant data
        variant_management: Variants = Variants()
        variant_management.load_from_profiles_path(profiles_path = Path(args.profiles_path), variant = args.variant, domain = args.domain)

        cwd = Path.cwd()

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

        if args.command in ['all', 'install', 'image+assembly']:
            # install tooling
            LOGGER.info('install tooling')
            target_image_builder.install()

        if args.command in ['all', 'image']:
            # Build the target test image. Everything which needs to
            # be on the qemu target image has to be copied to the
            # test_image_fs_extra_directory after that target_image_builder.create()
            # can be called.
            LOGGER.info('build target test image')
            self.__assemble_test_image_fs_extra_directory(variant_management, test_image_fs_extra_directory)
            target_image_builder.create()

        if args.command in ['all', 'assembly', 'image+assembly']:
            # Assemble all artifacts needed for the test execution in ut_dir folder.
            # The ut_dir folder can be mounted in the ut docker-image for
            # manual execution of tests.
            LOGGER.info('assemble test artifacts')

            ut_dir = cwd/'_ut'
            FsLocal.create_directory(ut_dir)

            # store variant data for later use in ut_run.py
            variant_management.store(ut_dir)

            # copy UT test execution entry point script
            FsLocal.copy(cwd/'tests'/'VRTE_UT'/'scripts'/'ut_run.py', ut_dir)

            # extract the images produced by JSPL to ut_dir
            target_image_builder.copy_target_image_files(ut_dir)

            # qemu_config.json for QEMU startup
            FsLocal.copy(cwd/'tests'/'VRTE_UT'/'scripts'/'qemu-config.json', ut_dir)

def main():
    """ main """
    ComSomeipSetupUnitTests().ara_dev_execute()

if __name__ == '__main__':
    main()
