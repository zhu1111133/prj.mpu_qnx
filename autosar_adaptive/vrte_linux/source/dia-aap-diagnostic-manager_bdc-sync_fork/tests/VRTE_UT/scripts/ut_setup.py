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
import os
import sys
from pathlib import Path
from typing import List
from pytatoo.target.target_image_builder import TargetImageBuilder
from pytatoo.fs.fs_local import FsLocal
from pytatoo.util import Util
from pytatoo.variant_management import VariantManagement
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
    googletest_vrte_requirement,
]

# number of parallel unit test executions
num_of_parallel_unit_test_executions = 4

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


## Search for files via pattern
# \param[in] f_dir         -- Folder to search for files
# \param[in] f_file_pattern -- Pattern used to select files from a given folder
# \return list of files (without excluded ones)
def get_files_via_pattern( f_dir, f_file_pattern, f_exclude_list ):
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


def write_uts_files(list_of_unit_tests, dest_test):
    # each num_of_parallel_unit_test_executions-th element is written into the same file
    global num_of_parallel_unit_test_executions
    if (num_of_parallel_unit_test_executions > len(list_of_unit_tests)):
        num_of_parallel_unit_test_executions = len(list_of_unit_tests)

    # initialize values
    stringList = []
    for index in range(0, num_of_parallel_unit_test_executions):
        stringList.append("export uts=\"")

    index = 0
    for elem in list_of_unit_tests:
        stringList[index] = stringList[index] + str(elem) + " "
        index = (index+1)%num_of_parallel_unit_test_executions

    # write the strings into uts files
    for index in range(0, num_of_parallel_unit_test_executions):
        current_file_name = f'uts{index}'
        current_file_path = dest_test/current_file_name
        current_file = None
        current_file = open(current_file_path,'w')
        current_file.write("%s\""%(stringList[index][0:len(stringList[index])-1]))
        current_file.close()
        LOGGER.info(current_file_path)


def assemble_test_image_fs_extra_directory(variant_management, test_image_fs_extra_directory):
    global num_of_parallel_unit_test_executions

    cwd = Path.cwd()

    # startup file "startup_test.sh"
    startup_test_sh_source = cwd/'tests'/'VRTE_UT'/'scripts'/variant_management.variant_data.target_info.operating_system.name/'startup_test.sh'
    FsLocal.copy(startup_test_sh_source, test_image_fs_extra_directory/'etc')

    # copy UTs with needed libs to test_image_fs_extra_directory
    source_build = cwd/'_build'
    source_tests = cwd/'tests'

    # libs
    dest_lib = test_image_fs_extra_directory/'lib'
    for lib in get_files_via_pattern( source_build /'lib', '*.so', LIBS_TO_REMOVE ):
        LOGGER.info( lib )
        FsLocal.copy(lib, dest_lib)

    # uCore ELF UT binary files
    # -> These will be called by scripts on class level
    #    (if we use _UT as name, our UTs will be executed twice)
    dest_ut = test_image_fs_extra_directory/'share'/'test'/'ut'
    for utBinary in get_files_via_pattern( source_build / 'bin', '*_BinUt', BINS_TO_REMOVE ):
        FsLocal.copy(utBinary, dest_ut)

    # DIAG UT files
    list_of_unit_tests = []
    for utBinary in get_files_via_pattern( source_build / 'bin', '*_UT', BINS_TO_REMOVE ):
        list_of_unit_tests.append(utBinary.name)
        FsLocal.copy(utBinary, dest_ut)

    if len(list_of_unit_tests) == 0:
        raise RuntimeError('No UTs available to test!')

    # json files for dia_ConfigParserVrteJson_UT
    FsLocal.copy(source_tests/'VRTE_UT'/'dia_ConfigParserVrteJson_UT'/'ConfigParserVrteJsonConfigNoChildUT.json', dest_ut)
    FsLocal.copy(source_tests/'VRTE_UT'/'dia_ConfigParserVrteJson_UT'/'ConfigParserVrteJsonConfigUT.json', dest_ut)
    # generate flatbuffer bin files from json
    schema = cwd/'libs'/'dia_vrte_dmconfig'/'DmConfig.fbs'
    json = dest_ut/'ConfigParserVrteJsonConfigNoChildUT.json'
    command = f'flatc -o {str(dest_ut)} --binary {str(schema)} {str(json)}'
    if os.system(command) != 0:
        print(f'"{command}" failed!')
        raise RuntimeError(f'"{command}" failed!')
    json = dest_ut/'ConfigParserVrteJsonConfigUT.json'
    command = f'flatc -o {str(dest_ut)} --binary {str(schema)} {str(json)}'
    if os.system(command) != 0:
        print(f'"{command}" failed!')
        raise RuntimeError(f'"{command}" failed!')

    # generate batch files "utsX" with UTs for parallel execution and add them
    if len(list_of_unit_tests) <= 12: # no parallel execution for up to 12 files (developer use case)
        num_of_parallel_unit_test_executions = 1
    LOGGER.info(f'num_of_parallel_unit_test_executions = {num_of_parallel_unit_test_executions}')
    dest_test = test_image_fs_extra_directory/'share'/'test'
    write_uts_files(list_of_unit_tests, dest_test)

    FsLocal.copy(
        source_tests/'VRTE_UT'/'scripts',
        dest_test,
        ['remove_pw.sh', 'run_ut_batch.sh', 'run_all_ut_batches.sh']
    )


def main():
    """ main """
    args: argparse.Namespace = Util.parse_arguments()
    # read variant data
    variant_management: VariantManagement = VariantManagement.instance(profiles=Path(args.profiles_path), variant=args.variant, domain=args.domain)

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

    if args.command in ['all', 'install']:
        # install tooling
        LOGGER.info('install tooling')
        target_image_builder.install()

    if args.command in ['all', 'image', 'image+assembly']:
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


if __name__ == '__main__':
    main()
