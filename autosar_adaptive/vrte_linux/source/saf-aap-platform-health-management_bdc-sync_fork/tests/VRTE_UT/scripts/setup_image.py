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
import glob
import sys
import re
from pathlib import Path
from typing import List
from pytatoo.target.target_image_builder import TargetImageBuilder
from pytatoo.fs import FsLocal
from pytatoo.util import Util
from pytatoo.variant_management import VariantManagement

sys.path.append(str(Path.cwd()))
from conanfile_phm_constants import PhmBaseConan
sys.path.append(str(Path.cwd().joinpath("tests")))
from setup_env import setup_env, parse_sanitizer_args

LOGGER: logging.Logger = logging.getLogger(__name__)

# number of parallel unit test executions
num_of_parallel_unit_test_executions = 6

# binaries which shall be ignored
BINS_TO_REMOVE = [
    'ut_to_remove_UT',
]

# libraries which shall be ignored
LIBS_TO_REMOVE = [
    'lib_to_remove.so',
]

def write_uts_files(list_of_unit_tests, dest_test):
    """
    each num_of_parallel_unit_test_executions-th element is written into the same file
    """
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
        current_file_path = dest_test.joinpath(current_file_name)
        current_file = None
        current_file = open(current_file_path,'w')
        current_file.write("%s\""%(string_list[index][0:len(string_list[index])-1]))
        current_file.close()
        LOGGER.info(current_file_path)


def assemble_test_image_fs_extra_directory(variant_management, test_image_fs_extra_directory: Path, domain, sanitizer : list):
    """
    Copy additional files to _ut_fs_extra directory:
        * ctc libraries
        * unit tests
        * unit test runner script
        * debug apps
        * phm_setup script

    :param: variant_management  Variant information
    :param: test_image_fs_extra_directory The target directory
    :param: domain  The target domain (i.e. Linux/Qnx)
    :param: sanitizer The list of enabled sanitizers (address, thread, undefined)
    """
    global num_of_parallel_unit_test_executions

    cwd = Path.cwd()

    dest_lib = test_image_fs_extra_directory.joinpath("lib")
    ctc_lib = cwd.joinpath("_bin", "tests", "phm", "unit", "lib", "libctchota.so")
    if ctc_lib.exists():
        FsLocal.copy(ctc_lib, dest_lib)

    # Copy debug apps for Linux target
    if "Linux" in domain:
        FsLocal.copy(cwd.joinpath("tools", "debug", "debug_apps"), test_image_fs_extra_directory)      

    setup_env(sanitizer, test_image_fs_extra_directory)

    dest_scripts = test_image_fs_extra_directory.joinpath('share', 'test')
    src_scripts = cwd.joinpath("tests", "VRTE_UT", "scripts")
    scripts = ["run_ut_batch.sh", "run_all_ut_batches.sh"]
    FsLocal.copy(src_scripts, dest_scripts, scripts)

    dest_ut = test_image_fs_extra_directory.joinpath('share', 'test', 'ut')
    unit_tests = glob.glob("_bin/tests/phm/unit/*_UT")
    unit_test_names = []
    for unit_test in unit_tests:
        FsLocal.copy (unit_test, dest_ut)
        unit_test_names.append(unit_test.rsplit("/", 1)[-1])

    # generate batch files "utsX" with UTs for parallel execution and add them
    if len(unit_test_names) <= 12: # no parallel execution for up to 12 files (developer use case)
        num_of_parallel_unit_test_executions = 1
    LOGGER.info(f'num_of_parallel_unit_test_executions = {num_of_parallel_unit_test_executions}')
    write_uts_files(unit_test_names, dest_scripts)

def main():
    """ main """
    args: argparse.Namespace = Util.parse_arguments(parse_sanitizer_args)

    # read variant data
    variant_management: VariantManagement = VariantManagement.instance(profiles=Path(args.profiles_path), variant=args.variant, domain=args.domain)

    cwd = Path.cwd()

    # create folder containing extra files that shall be stored on the target
    test_image_fs_extra_directory: Path = cwd.joinpath('_ut_fs_extra')
    FsLocal.create_directory(test_image_fs_extra_directory)

    runtime_dependencies = PhmBaseConan.unittest_runtime_dependencies
    if "linux" in args.variant:
        runtime_dependencies.extend(PhmBaseConan.unittest_runtime_dependencies_linux_only)

    # construct target test image object
    target_test_image: TargetImageBuilder = TargetImageBuilder(
        build_artifact_directory=cwd.joinpath('_ut_image'),
        filesystem_extra_directory=test_image_fs_extra_directory,
        additional_packages=runtime_dependencies,
        tool_base_directory=cwd.joinpath('_ut_tools')
    )

    if args.command in ['all', 'install']:
        # install tooling
        LOGGER.info('install tooling')
        target_test_image.install()

    if args.command in ['all', 'image', 'image+assembly']:
        # Build the target test image. Everything which needs to
        # be on the qemu target image has to be copied to the
        # test_image_fs_extra_directory after that target_test_image.create()
        # can be called.
        LOGGER.info('build target test image')
        assemble_test_image_fs_extra_directory(variant_management, test_image_fs_extra_directory, args.domain, args.sanitize)
        target_test_image.create()

    if args.command in ['all', 'assembly', 'image+assembly']:
        # Assemble all artifacts needed for the test execution in ut_dir folder.
        # The ut_dir folder can be mounted in the ut docker-image for
        # manual execution of tests.
        LOGGER.info('assemble test artifacts')

        ut_dir = cwd.joinpath('_ut')
        FsLocal.create_directory(ut_dir)

        # Store variant data for later use in conftest.py
        variant_management.store(ut_dir)

        # copy UT test execution entry point script
        FsLocal.copy(cwd.joinpath('tests', 'VRTE_UT', 'pytest'), ut_dir)
        FsLocal.copy(cwd.joinpath('tests', 'conftest.py'), ut_dir)

        # extract the images produced by JSPL to ut_dir
        target_test_image.copy_target_image_files(ut_dir)

        # qemu_config.json for QEMU startup
        FsLocal.copy(cwd.joinpath('tests', 'VRTE_UT', 'scripts', 'qemu-config.json'), ut_dir)

if __name__ == '__main__':
    main()
