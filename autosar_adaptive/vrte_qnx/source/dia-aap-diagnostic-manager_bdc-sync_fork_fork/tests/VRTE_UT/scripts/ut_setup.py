# @copyright 2022-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

""" unit test setup """
# precondition: primary packages are build with conan

import logging
import os
import sys
from pathlib import Path
from typing import List
from pytatoo import FsLocal, SetupUnitTest, TargetImageBuilder

sys.path.append(str(Path(__file__).resolve().parent.parent.parent.parent))
from conan_requirements import *


LOGGER: logging.Logger = logging.getLogger(__name__)
# activate the following line to see the complete logger output
# logging.basicConfig(level=logging.DEBUG)

#
# list all conan runtime dependencies needed on the target
#
conan_runtime_dependencies: List[str] = [
    core_types_requirement,
    ctc_requirement,
    googletest_vrte_requirement
]

# binaries which shall be ignored
BINS_TO_REMOVE = [
]

# libraries which shall be ignored
LIBS_TO_REMOVE = [
    'librb-diag.so',
    'librb-dm-dcm-vrte-config.so',
    'librb-dm-dcm-vrte.so',
    'librb-dm-dem-vrte.so',
    'librb-dm-flatcfg.so',
    'librb-dm-rbdiag-udsservices-vrte.so',
    'librb-dm-service-interfaces-vrte.so',
]


class DiaSetupUnitTests(SetupUnitTest):
    """ Setup unit tests implementation. """

    # number of parallel unit test executions. Note that in case of more than 3 parallel executions, the processes somehow
    # interfere, thus increasing the load
    __num_of_parallel_unit_test_executions = 3

    ## Search for files via pattern
    # \param[in] f_dir         -- Folder to search for files
    # \param[in] f_file_pattern -- Pattern used to select files from a given folder
    # \return list of files (without excluded ones)
    def _get_files_via_pattern(self, f_dir, f_file_pattern, f_exclude_list):
        LOGGER.info( "Searching folder: %s for %s", str( f_dir ), f_file_pattern )
        files = f_dir.glob( f_file_pattern )
        files_filtered = []
        # check if files shall be ignored
        for selected_file in files:
            if not selected_file.name in f_exclude_list:
                files_filtered.append( selected_file )
            else:
                LOGGER.debug( "removing from list: %s", str( selected_file ) )
        return files_filtered


    def _write_uts_files(self, list_of_unit_tests, dest_test):
        # each num_of_parallel_unit_test_executions-th element is written into the same file
        if (self.__num_of_parallel_unit_test_executions > len(list_of_unit_tests)):
            self.__num_of_parallel_unit_test_executions = len(list_of_unit_tests)

        # initialize values
        string_list = []
        for index in range(0, self.__num_of_parallel_unit_test_executions):
            string_list.append("export uts=\"")

        index = 0
        if 1 == self.__num_of_parallel_unit_test_executions:
            for elem in list_of_unit_tests:
                string_list[index] = string_list[index] + str(elem) + " "
        else:
            for elem in list_of_unit_tests:
                if str(elem) == "DTCInformation_UT":
                    #put the longest running DTCInformation_UT into an own batch. This test runs for 60 seconds
                    # All other elements will be distributed into the other batches.
                    string_list[self.__num_of_parallel_unit_test_executions-1] = string_list[self.__num_of_parallel_unit_test_executions-1] + str(elem) + " "
                else:
                    string_list[index] = string_list[index] + str(elem) + " "
                    index = (index+1)%(self.__num_of_parallel_unit_test_executions-1)

        # write the strings into uts files
        for index in range(0, self.__num_of_parallel_unit_test_executions):
            current_file_name = f'uts{index}'
            current_file_path = dest_test/current_file_name
            current_file = None
            current_file = open(current_file_path, 'w', encoding='UTF-8')
            current_file.write("%s\""%(string_list[index][0:len(string_list[index])-1]))
            current_file.close()
            LOGGER.info(current_file_path)


    def _assemble_test_image_fs_extra_directory(self, test_image_fs_extra_directory):
        # startup file "startup_test.sh"
        startup_test_sh_source = self.paths.unit_test_scripts_path/self.variant_data.target_info.operating_system.name/'startup_test.sh'
        FsLocal.copy(startup_test_sh_source, test_image_fs_extra_directory/'etc')

        # copy UTs with needed libs to test_image_fs_extra_directory
        source_build = self.paths.cwd/'_build'
        source_tests = self.paths.cwd/'tests'

        # libs
        dest_lib = test_image_fs_extra_directory/'lib'
        for lib in self._get_files_via_pattern( source_build /'lib', '*.so', LIBS_TO_REMOVE ):
            LOGGER.info( lib )
            FsLocal.copy(lib, dest_lib)

        # uCore ELF UT binary files
        # -> These will be called by scripts on class level
        #    (if we use _UT as name, our UTs will be executed twice)
        dest_ut = test_image_fs_extra_directory/'share'/'test'/'ut'
        for ut_binary in self._get_files_via_pattern( source_build / 'bin', '*_BinUt', BINS_TO_REMOVE ):
            FsLocal.copy(ut_binary, dest_ut)

        # DIAG UT files
        list_of_unit_tests = []
        for ut_binary in self._get_files_via_pattern( source_build / 'bin', '*_UT', BINS_TO_REMOVE ):
            list_of_unit_tests.append(ut_binary.name)
            FsLocal.copy(ut_binary, dest_ut)

        if len(list_of_unit_tests) == 0:
            raise RuntimeError('No UTs available to test!')

        # generate batch files "utsX" with UTs for parallel execution and add them
        if len(list_of_unit_tests) <= 12: # no parallel execution for up to 12 files (developer use case)
            self.__num_of_parallel_unit_test_executions = 1
        LOGGER.info('num_of_parallel_unit_test_executions = %s', self.__num_of_parallel_unit_test_executions)
        dest_test = test_image_fs_extra_directory/'share'/'test'
        self._write_uts_files(list_of_unit_tests, dest_test)

        FsLocal.copy(
            source_tests/'VRTE_UT'/'scripts',
            dest_test,
            ['remove_pw.sh', 'run_ut_batch.sh', 'run_all_ut_batches.sh']
        )

    def execute(self):
        """ Setup method. """
        LOGGER.info('Setting up DIA unit tests.')

        # create folder containing extra files that shall be stored on the target
        test_image_fs_extra_directory: Path = self.paths.cwd.joinpath('_ut_fs_extra')
        FsLocal.create_directory(test_image_fs_extra_directory)

        # construct target test image object
        target_image_builder: TargetImageBuilder = TargetImageBuilder(
            build_artifact_directory=self.paths.cwd.joinpath('_ut_image'),
            filesystem_extra_directory=test_image_fs_extra_directory,
            additional_packages=conan_runtime_dependencies,
            tool_base_directory=self.paths.cwd.joinpath('_ut_tools')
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
            self._assemble_test_image_fs_extra_directory(test_image_fs_extra_directory)
            target_image_builder.create()

        if self.arguments.get_argument('command') in ['all', 'assembly', 'image+assembly']:
            # Assemble all artifacts needed for the test execution in self.paths.unit_test_executable_path folder.
            # The self.paths.unit_test_executable_path folder can be mounted in the ut docker-image for
            # manual execution of tests.
            LOGGER.info('assemble test artifacts')

            # copy UT test execution entry point script
            FsLocal.copy(self.paths.unit_test_scripts_path / 'ut_run.py', self.paths.unit_test_executable_path)

            # extract the images produced by JSPL to self.paths.unit_test_executable_path
            target_image_builder.copy_target_image_files(self.paths.unit_test_executable_path)

            # qemu_config.json for QEMU startup
            FsLocal.copy(self.paths.unit_test_scripts_path / 'qemu-config.json', self.paths.unit_test_executable_path)


if __name__ == '__main__':
    DiaSetupUnitTests().ara_dev_execute()
