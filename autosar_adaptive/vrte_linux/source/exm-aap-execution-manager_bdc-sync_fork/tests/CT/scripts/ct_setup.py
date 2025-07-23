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
from pytatoo.target.target_image_builder import TargetImageBuilder
from pytatoo.util import Util
from pytatoo.fs.fs_local import FsLocal
from pytatoo.variant_management import VariantManagement
sys.path.append(str(Path(__file__).resolve().parent.parent.parent.parent))
import conanfile_constants


LOGGER: logging.Logger = logging.getLogger(__name__)


#
# list all conan runtime dependencies needed on the target
#
conan_runtime_dependencies: List[str] = [
    conanfile_constants.core_types
]

# number of parallel unit test executions
num_of_parallel_comp_test_executions = 6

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
def get_files_via_pattern( dir, file_pattern, exclude_list ):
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


def write_cts_files(list_of_comp_tests, dest_test):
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


def assemble_test_image_fs_extra_directory(variant_management, test_image_fs_extra_directory):
    global num_of_parallel_comp_test_executions

    cwd = Path.cwd()

    # starup file "startup_test.sh"
    startup_test_sh_source = cwd/'tests'/'CT'/'scripts'/variant_management.variant_data.variant/variant_management.variant_data.domain/'startup_test.sh'
    FsLocal.copy(startup_test_sh_source, test_image_fs_extra_directory/'etc')

    # copy CTs with needed libs to test_image_fs_extra_directory
    source_build = cwd.joinpath('_build')
    source_tests = cwd.joinpath('tests')
    source_libs =  cwd.joinpath('_ut_libs')
    
    #TODO  Copy required bin files to run arxml UTs
    # FsLocal.copy(
    #     cwd/'_bin'/'tests'/'VRTE_QT',
    #     test_image_fs_extra_directory/'tests')

    # libs
    dest_lib = test_image_fs_extra_directory/'lib'
    for lib in get_files_via_pattern( source_libs ,  '**/*', LIBS_TO_REMOVE ):
        FsLocal.copy(lib, dest_lib)

     # libs (i.e. libctchota.so)
    for lib in get_files_via_pattern( source_build / 'tests' / 'CT', 'libctchota.so', LIBS_TO_REMOVE ):
        LOGGER.info( lib )
        FsLocal.copy(lib, dest_lib)
    # CTs
    dest_ct = test_image_fs_extra_directory/'share'/'test'/'ct'
    list_of_comp_tests = []
    LOGGER.info(f"Unit test directory: {source_build / 'tests' / 'CT'}")
    for ct_binary in get_files_via_pattern( source_build / 'tests' / 'CT', '**/gtest*', BINS_TO_REMOVE):
        list_of_comp_tests.append(ct_binary.name)
        FsLocal.copy(ct_binary, dest_ct)
    LOGGER.info(f"Component test list: {list_of_comp_tests}")
    # add futher files needed ...

    if len(list_of_comp_tests) == 0:
        raise RuntimeError('No CTs available to test!')

    # generate batch files "utsX" with UTs for parallel execution and add them
    if len(list_of_comp_tests) <= 12: # no parallel execution for up to 12 files (developer use case)
        num_of_parallel_comp_test_executions = 1
    LOGGER.info(f'num_of_parallel_comp_test_executions = {num_of_parallel_comp_test_executions}')
    dest_test = test_image_fs_extra_directory/'share'/'test'
    write_cts_files(list_of_comp_tests, dest_test)

    FsLocal.copy(
        source_tests/'CT'/'scripts',
        dest_test,
        ['run_ct_batch.sh', 'run_all_ct_batches.sh']
    )


# def assemble_test_image_fs_extra_directory(variant_management, test_image_fs_extra_directory):
#     """Helper function to assemble everything needed for UT execution

#     This helper function is used to copy everything needed for unit test 
#     execution. The files and folders are copied to the given location 
#     'test_image_fs_extra_directory' (usually _ut_fs_extra). After image creation, 
#     the content at 'test_image_fs_extra_directory' will be available at /opt/vrte/ on the target.
#     """

#     global num_of_parallel_comp_test_executions

#     cwd = Path.cwd()

#     # copy libs
#     dest_lib = test_image_fs_extra_directory.joinpath("lib")
#     # FsLocal.copy(cwd.joinpath("_bin/lib/libpipc.so"), dest_lib)
#     # ctc_lib = cwd.joinpath("_bin", "VRTE_UT", "lib", "libctchota.so")
#     ctc_lib = cwd.joinpath("_ut_libs")
#     LOGGER.info("****************")
#     LOGGER.info(ctc_lib)
#     LOGGER.info(dest_lib)
#     LOGGER.info(ctc_lib.exists())
#     LOGGER.info("****************")
#     if ctc_lib.exists():
#         FsLocal.copy(ctc_lib, dest_lib)

#     # copy scripts
#     dest_scripts = test_image_fs_extra_directory.joinpath('share', 'test')
#     src_scripts = cwd.joinpath("tests", "UTs", "pytatoo")
#     scripts = ["run_ut_batch.sh", "run_all_ut_batches.sh"]
#     FsLocal.copy(src_scripts, dest_scripts, scripts)

#     # copy UTs
#     dest_ut = test_image_fs_extra_directory.joinpath('share', 'test', 'ut')
#     ut_bin = cwd.joinpath("_bin", "share", "tests", "VRTE_UT")
#     ut_bin_search = str(ut_bin) + "/*_UT/*/*/*_UT"
#     unit_tests = glob.glob(ut_bin_search)
#     unit_test_names = []
#     for unit_test in unit_tests:
#         FsLocal.copy(unit_test, dest_ut)
#         unit_test_names.append(unit_test.rsplit("/", 1)[-1])

#     # generate batch files "utsX" with UTs for parallel execution and add them
#     if len(unit_test_names) <= 12:  # no parallel execution for up to 12 files (developer use case)
#         num_of_parallel_comp_test_executions = 1
#     LOGGER.info(
#         f'num_of_parallel_comp_test_executions = {num_of_parallel_comp_test_executions}')
#     dest_test = test_image_fs_extra_directory/'share'/'test'
#     write_cts_files(unit_test_names, dest_test)


def main():
    """ main """
    LOGGER.info("EXM Component Test setup\n")

    args: argparse.Namespace = Util.parse_arguments()
    # read variant data
    variant_management: VariantManagement = VariantManagement.instance(
        profiles=Path(args.profiles_path), variant=args.variant, domain=args.domain)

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
        assemble_test_image_fs_extra_directory(variant_management, test_image_fs_extra_directory)
        target_image_builder.create()

    if args.command in ['all', 'assembly', 'image+assembly']:
        # Assemble all artifacts needed for the test execution in ut_dir folder.
        # The ut_dir folder can be mounted in the ut docker-image for
        # manual execution of tests.
        LOGGER.info('assemble test artifacts')




    # if args.command in ['all', 'install']:
    #     # install tooling
    #     LOGGER.info('install tooling')
    #     target_image_builder.install()

    # if args.command in ['all', 'image', 'image+assembly']:
    #     # Build the target test image. Everything which needs to
    #     # be on the qemu target image has to be copied to the
    #     # test_image_fs_extra_directory after that target_image_builder.create()
    #     # can be called.
    #     LOGGER.info('build target test image')
    #     assemble_test_image_fs_extra_directory(
    #         variant_management, test_image_fs_extra_directory)
    #     target_image_builder.create()

    # if args.command in ['all', 'assembly', 'image+assembly']:
    #     # Assemble all artifacts needed for the test execution in ut_dir folder.
    #     # The ut_dir folder can be mounted in the ut docker-image for
    #     # manual execution of tests.
    #     LOGGER.info('assemble test artifacts')

        ct_dir = cwd/'_ct'
        FsLocal.create_directory(ct_dir)

        # store variant data for later use in bt_run.py
        variant_management.store(ct_dir)

        # copy UT test execution entry point script
        FsLocal.copy(cwd.joinpath('tests', 'CT',
                  'scripts', 'test_CTs.py'), ct_dir)

        FsLocal.copy(cwd.joinpath('tests', 'CT',
                  'scripts', 'gtestparse.py'), ct_dir)

        FsLocal.copy(cwd.joinpath('tests', 'CT',
                  'scripts', 'XFailList.csv'), ct_dir)


        # copy common pytest fixtures
        FsLocal.copy(cwd.joinpath('tests', 'conftest.py'), ct_dir)

        # extract the images produced by JSPL to ut_dir
        target_image_builder.copy_target_image_files(ct_dir)

        # qemu_config.json for QEMU startup
        FsLocal.copy(cwd.joinpath('tests', 'CT', 'scripts', 'qemu-config.json'), ct_dir)


if __name__ == '__main__':
    main()
