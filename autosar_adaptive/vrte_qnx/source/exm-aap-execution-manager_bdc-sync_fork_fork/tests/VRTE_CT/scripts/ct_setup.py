""" component test setup """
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
from pytatoo import FsLocal, SetupComponentTest, TargetImageBuilder
from pytatoo.util import Util
from pytatoo.fs.fs_local import FsLocal
from pytatoo.variants import VariantData, Variants
sys.path.append(str(Path(__file__).resolve().parent.parent.parent.parent))
import conanfile_constants


LOGGER: logging.Logger = logging.getLogger(__name__)


#
# list all conan runtime dependencies needed on the target
#
conan_runtime_dependencies: List[str] = [
    conanfile_constants.core_types,
    conanfile_constants.ucms_ipc,
    conanfile_constants.phm_lib,
    conanfile_constants.safe_json_parser,
    conanfile_constants.log_dlt_lib,
]

# number of parallel component test executions
num_of_parallel_comp_test_executions = 1

# binaries which shall be ignored
BINS_TO_REMOVE = [
    'ct_to_remove_CT',
    'gtest_main.cpp.o',
    'gtest_main.cpp.o.d',
    'gtest_exm_config_empty'
]

# libraries which shall be ignored
LIBS_TO_REMOVE = [
    'lib_to_remove.so',
]


## Search for files via pattern
#
# \param[in] dir          -- folder to search for files
# \param[in] file_pattern -- pattern used to select files from a given folder
#                            use "**/..." for recursive
# \param[in] exclude_list -- files to exclude
# \return list of files (without excluded ones)
class ExmSetupComponentTests(SetupComponentTest):

    def get_files_via_pattern(self, dir, file_pattern, exclude_list ):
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


    def write_cts_files(self, list_of_comp_tests, dest_test):
        """Create files with batches of CTs at 'dest_test' based on 'list_of_comp_tests'

        This function creates files called 'cts<index>' at the location 'dest_test' for
        parallel execution later on. Those files contain a batch of CTs each, based on the provided
        'list_of_comp_tests'. The CTs are split into 'num_of_parallel_comp_test_executions' batches.
        """

        # each num_of_parallel_comp_test_executions-th element is written into the same file
        global num_of_parallel_comp_test_executions
        if (num_of_parallel_comp_test_executions > len(list_of_comp_tests)):
            num_of_parallel_comp_test_executions = len(list_of_comp_tests)

        # initialize values
        string_list = []
        for index in range(0, num_of_parallel_comp_test_executions):
            string_list.append("export cts=\"")

        index = 0
        for elem in list_of_comp_tests:
            string_list[index] = string_list[index] + str(elem) + " "
            index = (index+1) % num_of_parallel_comp_test_executions

        # write the strings into uts files
        for index in range(0, num_of_parallel_comp_test_executions):
            current_file_name = f'cts{index}'
            current_file_path = dest_test/current_file_name
            current_file = None
            current_file = open(current_file_path, 'w')
            current_file.write("%s\"" %
                            (string_list[index][0:len(string_list[index])-1]))
            current_file.close()
            LOGGER.info(current_file_path)


    def assemble_test_image_fs_extra_directory(self, test_image_fs_extra_directory):
        global num_of_parallel_comp_test_executions

        cwd = Path.cwd()

        # starup file "startup_test.sh"
        startup_test_sh_source = self.paths.component_test_scripts_path.joinpath(self.variant_data.target_info.operating_system.name, self.variant_data.domain, 'startup_test.sh')
        # startup_test_sh_source = cwd/'tests'/'VRTE_CT'/'scripts'/variants.variant_data.variant/variants.variant_data.domain/'startup_test.sh'
        FsLocal.copy(startup_test_sh_source, test_image_fs_extra_directory/'etc')

        # copy CTs with needed libs to test_image_fs_extra_directory
        binaries = cwd.joinpath('_bin', 'tests', 'VRTE_CT')
        ct_libs = cwd.joinpath('_bin', '_ct_libs')
        source_libs =  cwd.joinpath('_ut_libs')
        source_add_libs = cwd.joinpath('_build')
        dummy_libs = cwd.joinpath('_bin', 'lib')

        # libs
        dest_lib = test_image_fs_extra_directory/'lib'
        for lib in self.get_files_via_pattern(ct_libs, '**/*', LIBS_TO_REMOVE):
            FsLocal.copy(lib, dest_lib)
        for lib in self.get_files_via_pattern(source_libs, '**/*', LIBS_TO_REMOVE):
            FsLocal.copy(lib, dest_lib)
        for lib in self.get_files_via_pattern( source_add_libs ,  '**/libxaap-processstate-client.so', LIBS_TO_REMOVE ):
            FsLocal.copy(lib, dest_lib)  
        for lib in self.get_files_via_pattern(source_add_libs,  '**/librb-ara-exec-state-client.so', LIBS_TO_REMOVE ):
            FsLocal.copy(lib, dest_lib)  
        for lib in self.get_files_via_pattern(source_add_libs,  '**/librb-thclt.so', LIBS_TO_REMOVE ):
            FsLocal.copy(lib, dest_lib) 
        for lib in self.get_files_via_pattern(source_add_libs,  '**/librb-state-client.so', LIBS_TO_REMOVE ):
            FsLocal.copy(lib, dest_lib)

        # dummy libs
        for lib in self.get_files_via_pattern(dummy_libs, '**/*', LIBS_TO_REMOVE):
            FsLocal.copy(lib, dest_lib)

        # CTs
        dest_ct = test_image_fs_extra_directory/'share'/'test'/'VRTE_CT'
        list_of_comp_tests = []
        LOGGER.info(f"Component test directory: {binaries}")
        for ct_binary in self.get_files_via_pattern(binaries, '**/*_CT', BINS_TO_REMOVE):
            if not ct_binary.is_dir():
                list_of_comp_tests.append(ct_binary.name)
                FsLocal.copy(ct_binary, dest_ct)
        LOGGER.info(f"Component test list: {list_of_comp_tests}")

        #dummy ucmsipc_bin
        dest_ct = test_image_fs_extra_directory/'share'/'test'/'ct'/'dummy_ucms_bin'
        FsLocal.copy(cwd/'tests' /'common'/'dummy_ucms_bin'/'ucmsipc__SWCL_ExM_QT_flatcfg.bin', dest_ct)
        # add futher files needed ...

        if len(list_of_comp_tests) == 0:
            raise RuntimeError('No CTs available to test!')

        # generate batch files "ctsX" with CTs for parallel execution and add them
        if len(list_of_comp_tests) <= 12: # no parallel execution for up to 12 files (developer use case)
            num_of_parallel_comp_test_executions = 1
        LOGGER.info(f'num_of_parallel_comp_test_executions = {num_of_parallel_comp_test_executions}')
        dest_test = test_image_fs_extra_directory/'share'/'test'
        self.write_cts_files(list_of_comp_tests, dest_test)

        FsLocal.copy(
            self.paths.component_test_scripts_path,
            dest_test,
            ['run_ct_batch.sh', 'run_all_ct_batches.sh']
        )


    def execute(self):
        """ main """
        LOGGER.info("EXM Component Test setup\n")

        cwd = Path.cwd()

        # create folder containing extra files that shall be stored on the target
        test_image_fs_extra_directory: Path = cwd/'_ct_fs_extra'
        FsLocal.create_directory(test_image_fs_extra_directory)

        # construct target test image object
        target_image_builder: TargetImageBuilder = TargetImageBuilder(
            build_artifact_directory=cwd/'_ct_image',
            filesystem_extra_directory=test_image_fs_extra_directory,
            additional_packages=conan_runtime_dependencies,
            tool_base_directory=cwd/'_ct_tools'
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
            self.assemble_test_image_fs_extra_directory(test_image_fs_extra_directory)
            target_image_builder.create()

        if self.arguments.get_argument('command') in ['all', 'assembly', 'image+assembly']:
            # Assemble all artifacts needed for the test execution in ct_dir folder.
            # The ct_dir folder can be mounted in the ct docker-image for
            # manual execution of tests.
            LOGGER.info('assemble test artifacts')

            ct_dir = cwd/'_ct'
            ct_logs_dir = ct_dir/'_logs_to_check'

            # FsLocal.create_directory(ct_dir)

            # copy CT test execution entry point script
            FsLocal.copy(cwd.joinpath(self.paths.component_test_scripts_path, 'test_CTs.py'), ct_dir)

            FsLocal.copy(cwd.joinpath(self.paths.component_test_scripts_path, 'gtestparse.py'), ct_dir)

            FsLocal.copy(cwd.joinpath(self.paths.component_test_scripts_path, 'XFailList.csv'), ct_dir)

            # extract the images produced by JSPL to ct_dir
            target_image_builder.copy_target_image_files(ct_dir)

            # qemu_config.json for QEMU startup
            FsLocal.copy(cwd.joinpath(self.paths.component_test_scripts_path, 'qemu-config.json'), ct_dir)

            # CT expected logs
            LOGGER.info(f"Copy expected logs to dir {ct_logs_dir}")
            for log in self.get_files_via_pattern(cwd / 'tests' / 'VRTE_CT', '**/*_CT/logs_to_check/*_logs.txt', []):
                FsLocal.copy(log, ct_logs_dir)

if __name__ == '__main__':
    ExmSetupComponentTests().ara_dev_execute()
