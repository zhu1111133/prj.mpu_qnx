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
from pathlib import Path
from typing import List
from pytatoo import FsLocal, SetupUnitTest, TargetImageBuilder
from pytatoo.util import Util
from pytatoo.fs.fs_local import FsLocal
from pytatoo.variants import VariantData, Variants, TargetInfo
import os

sys.path.append(str(Path(__file__).resolve().parent.parent.parent.parent))
import conanfile_constants


LOGGER: logging.Logger = logging.getLogger(__name__)


#
# list all conan runtime dependencies needed on the target
#
conan_runtime_dependencies: List[str] = [
    conanfile_constants.core_types,
    conanfile_constants.ucms_ipc,
    conanfile_constants.ctc,
    conanfile_constants.phm_lib,
    conanfile_constants.pipc,
    conanfile_constants.safe_json_parser,
    conanfile_constants.log_dlt_lib,
]

# binaries which shall be ignored
BINS_TO_REMOVE = [
    'ut_to_remove_UT',
]

# libraries which shall be ignored
LIBS_TO_REMOVE = [
    'lib_to_remove.so',
]


class ExmSetupUnitTests(SetupUnitTest):
    """ Setup unit tests implementation. """

    # number of parallel unit test executions
    num_of_parallel_unit_test_executions = 1

    ## Search for files via pattern
    #
    # \param[in] dir          -- folder to search for files
    # \param[in] file_pattern -- pattern used to select files from a given folder
    #                            use "**/..." for recursive
    # \param[in] exclude_list -- files to exclude
    # \return list of files (without excluded ones)
    def get_files_via_pattern(self, dir, file_pattern, exclude_list ):
        """ Search for files via pattern. """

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


    def write_uts_files(self, list_of_unit_tests, dest_test):
        """ Missing docs... """
        # each num_of_parallel_unit_test_executions-th element is written into the same file
        self.num_of_parallel_unit_test_executions
        if (self.num_of_parallel_unit_test_executions > len(list_of_unit_tests)):
            self.num_of_parallel_unit_test_executions = len(list_of_unit_tests)

        # initialize values
        string_list = []
        for index in range(0, self.num_of_parallel_unit_test_executions):
            string_list.append("export uts=\"")

        index = 0
        for elem in list_of_unit_tests:
            # state_client_UT and fgclt_UT are set to the same uts(0) because of dependencies
            if(elem == "state_client_UT") or (elem == "fgclt_UT"):
                index = 0
            string_list[index] = string_list[index] + str(elem) + " "
            index = (index+1)%self.num_of_parallel_unit_test_executions

        # write the strings into uts files
        for index in range(0, self.num_of_parallel_unit_test_executions):
            current_file_name = f'uts{index}'
            current_file_path = dest_test/current_file_name
            current_file = None
            current_file = open(current_file_path,'w')
            current_file.write("%s\""%(string_list[index][0:len(string_list[index])-1]))
            current_file.close()
            LOGGER.info(current_file_path)


    def assemble_test_image_fs_extra_directory(self, test_image_fs_extra_directory):
        """ Missing docs... """
        cwd = Path.cwd()

        startup_test_sh_source = self.paths.unit_test_scripts_path.joinpath(self.variant_data.target_info.operating_system.name, self.variant_data.domain, 'startup_test.sh')
        FsLocal.copy(startup_test_sh_source, test_image_fs_extra_directory/'etc')

        # copy UTs with needed libs to test_image_fs_extra_directory
        source_build = cwd.joinpath('_build')
        source_tests = cwd.joinpath('tests')
        source_libs =  cwd.joinpath('_ut_libs')
        source_add_libs = cwd.joinpath('_build')

        dest_lib = test_image_fs_extra_directory/'lib'
        for lib in self.get_files_via_pattern( source_add_libs ,  '**/libxaap-processstate-client.so', LIBS_TO_REMOVE ):
            LOGGER.info( lib )
            FsLocal.copy(lib, dest_lib)
        for lib in self.get_files_via_pattern( source_add_libs ,  '**/librb-ara-exec-state-client.so', LIBS_TO_REMOVE ):
            LOGGER.info( lib )
            FsLocal.copy(lib, dest_lib)  
        for lib in self.get_files_via_pattern( source_add_libs ,  '**/librb-thclt.so', LIBS_TO_REMOVE ):
            LOGGER.info( lib )
            FsLocal.copy(lib, dest_lib) 
        for lib in self.get_files_via_pattern( source_add_libs ,  '**/librb-state-client.so', LIBS_TO_REMOVE ):
            LOGGER.info( lib )
            FsLocal.copy(lib, dest_lib)   

        #TODO  Copy required bin files to run arxml UTs
        # FsLocal.copy(
        #     cwd/'_bin'/'tests'/'VRTE_BT',
        #     test_image_fs_extra_directory/'tests')

        #print the files from the _ut_libs
        LOGGER.info(os.listdir(source_libs))

        # libs
        dest_lib = test_image_fs_extra_directory/'lib'
        for lib in self.get_files_via_pattern( source_libs ,  '**/*', LIBS_TO_REMOVE ):
            FsLocal.copy(lib, dest_lib)

        # libs (i.e. libctchota.so)
        for lib in self.get_files_via_pattern( source_build / 'tests' / 'VRTE_UT', 'libctchota.so', LIBS_TO_REMOVE ):
            LOGGER.info( lib )
            FsLocal.copy(lib, dest_lib)
        # UTs
        dest_ut = test_image_fs_extra_directory/'share'/'test'/'ut'
        list_of_unit_tests = []
        for ut_binary in self.get_files_via_pattern( source_build / 'tests' / 'VRTE_UT', '**/*_UT', BINS_TO_REMOVE):
            list_of_unit_tests.append(ut_binary.name)
            FsLocal.copy(ut_binary, dest_ut)
        LOGGER.info(f"Unit test list: {list_of_unit_tests}")

        #dummy ucmsipc_bin
        dest_ut = test_image_fs_extra_directory/'share'/'test'/'ut'/'dummy_ucms_bin'
        FsLocal.copy(cwd/'tests' /'common'/'dummy_ucms_bin'/'ucmsipc__SWCL_ExM_QT_flatcfg.bin', dest_ut)
        # add futher files needed ...

        if len(list_of_unit_tests) == 0:
            raise RuntimeError('No UTs available to test!')

        # generate batch files "utsX" with UTs for parallel execution and add them
        if len(list_of_unit_tests) <= 12: # no parallel execution for up to 12 files (developer use case)
            self.num_of_parallel_unit_test_executions = 1
        LOGGER.info(f'num_of_parallel_unit_test_executions = {self.num_of_parallel_unit_test_executions}')
        dest_test = test_image_fs_extra_directory/'share'/'test'
        self.write_uts_files(list_of_unit_tests, dest_test)

        FsLocal.copy(
            source_tests/'VRTE_UT'/'scripts',
            dest_test,
            ['run_ut_batch.sh', 'run_all_ut_batches.sh']
        )


    def execute(self):
        """ Setup method """
        LOGGER.info('Setting up EXM unit tests.')

        # args: argparse.Namespace = Util.parse_arguments()

        # read variant data
        # variants: Variants = Variants()
        # variants.load_from_profiles_path(profiles_path=Path(args.profiles_path), variant=args.variant, domain=args.domain)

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

        if self.arguments.get_argument('command') in ['all', 'install']:
        # if self.args.command in ['all', 'install', 'image+assembly']:
            # install tooling
            LOGGER.info('install tooling')
            target_image_builder.install()

        if self.arguments.get_argument('command') in ['all', 'image', 'image+assembly']:
        # if self.args.command in ['all', 'image']:
            # Build the target test image. Everything which needs to
            # be on the qemu target image has to be copied to the
            # test_image_fs_extra_directory after that target_image_builder.create()
            # can be called.
            LOGGER.info('build target test image')
            self.assemble_test_image_fs_extra_directory(test_image_fs_extra_directory)
            target_image_builder.create()

        if self.arguments.get_argument('command') in ['all', 'assembly', 'image+assembly']:
        # if self.args.command in ['all', 'assembly', 'image+assembly']:
            # Assemble all artifacts needed for the test execution in ut_dir folder.
            # The ut_dir folder can be mounted in the ut docker-image for
            # manual execution of tests.
            LOGGER.info('assemble test artifacts')
            ut_dir = cwd/'_ut'

            # copy UT test execution entry point script
            FsLocal.copy(cwd.joinpath('tests', 'VRTE_UT',
                    'scripts', 'test_UTs.py'), ut_dir)
            FsLocal.copy(cwd.joinpath('tests', 'VRTE_UT',
                    'scripts', 'XFailList.csv'), ut_dir)

            # extract the images produced by JSPL to ut_dir
            target_image_builder.copy_target_image_files(ut_dir)

            # qemu_config.json for QEMU startup
            FsLocal.copy(cwd/'tests'/'VRTE_UT'/'scripts'/'qemu-config.json', ut_dir)


if __name__ == '__main__':
    ExmSetupUnitTests().ara_dev_execute()
