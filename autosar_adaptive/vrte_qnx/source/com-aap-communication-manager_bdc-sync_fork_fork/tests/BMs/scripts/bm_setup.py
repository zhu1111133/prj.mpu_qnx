""" Benchmark test setup """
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
from pathlib import Path
import os
import sys

from pytatoo.target.target_image_builder import TargetImageBuilder
from pytatoo.fs.fs_local import FsLocal
from pytatoo.util import Util
from pytatoo.variants import Variants

sys.path.append(os.path.dirname(os.path.dirname(
    os.path.dirname(os.path.dirname(__file__)))))
from conanfile_base_com import ComCommunicationManagerBase  # NOQA

sys.path.append("tests/common/pytatoo")
import pytatoo_common  # NOQA

logging.basicConfig(level=logging.WARN)
LOGGER: logging.Logger = logging.getLogger(__name__)


# list all conan runtime dependencies needed on the target
conan_runtime_dependencies = ComCommunicationManagerBase.binarytest_requirements


def assemble_test_image_fs_extra_directory(variants: Variants, test_image_fs_extra_directory):
    """ 
    Copy all necessary test artifacts to the 'test_image_fs_extra_directory'.
    This includes but is not limited to scripts, binaries, libraries, keystores and so forth.
    """
    cwd = Path.cwd()

    FsLocal.copy(cwd/'tests'/'common'/'pytatoo'/'scripts'/variants.variant_data.domain,
                 test_image_fs_extra_directory/'etc',
                 ['startup_test.sh', 'shell_settings.sh'])

    FsLocal.copy(cwd/'_bin'/'rb-com'/'bin',
                 test_image_fs_extra_directory)

    FsLocal.copy(cwd/'_bin'/'share'/'tests'/'BMs',
                 test_image_fs_extra_directory/'share'/'tests')

    FsLocal.copy(cwd/'_build'/'_build'/'external'/'benchmark'/'src',
                 test_image_fs_extra_directory/'lib',
                 ["libbenchmark.so", "libbenchmark.so.1", "libbenchmark.so.1.6.0"])

    pytatoo_common.copy_common_libs(test_image_fs_extra_directory/'lib')


def main():
    """ 
    Main function of this script.

    Example for running it:
    `python3 <path_to_script>/bm_setup.py -p _sys_variants -d VRTEonQNX -v prp_class1_qnx_qemu_x86`

    This includes the following arguments:
    - p --> Path to contents of system_variant_profiles package. Default: '_sys_variants'
    - d --> Domain identifier.
    - v --> Variant identifier.
    """
    cwd = Path.cwd()

    args: argparse.Namespace = Util.parse_arguments()
    # read variant data
    variants: Variants = Variants()
    variants.load_from_profiles_path(
        profiles_path=Path(args.profiles_path), variant=args.variant, domain=args.domain)

    # create folder containing extra files that shall be stored on the target
    test_image_fs_extra_directory: Path = cwd/'_bm_fs_extra'
    FsLocal.create_directory(test_image_fs_extra_directory)

    # construct target test image object
    target_image_builder: TargetImageBuilder = TargetImageBuilder(
        build_artifact_directory=cwd/'_bm_image',
        filesystem_extra_directory=test_image_fs_extra_directory,
        additional_packages=conan_runtime_dependencies,
        tool_base_directory=cwd/'_bm_tools'
    )

    if args.command in ['all', 'install']:
        # install tooling
        LOGGER.info('install tooling')
        target_image_builder.install()

    if args.command in ['all', 'image', 'image+assembly']:
        # Build the target test image. Everything which needs to
        # be on the qemu target image has to be copied to the
        # test_image_fs_extra_directory after that target_test_image.create()
        # can be called.
        LOGGER.info('build target test image')
        assemble_test_image_fs_extra_directory(
            variants, test_image_fs_extra_directory)
        target_image_builder.create()

    if args.command in ['all', 'assembly', 'image+assembly']:
        # Assemble all artifacts needed for the test execution in test_dir folder.
        # The test_dir folder can be mounted in the bm docker-image for
        # manual execution of tests.
        LOGGER.info('assemble test artifacts')

        test_dir = cwd/'_bm'
        FsLocal.create_directory(test_dir)

        # store variant data for later use in bm_run.py
        variants.store(test_dir)

        # extract the images produced by JSPL to test_dir
        target_image_builder.copy_target_image_files(test_dir)

        # QEMU config jsons for QEMU startup - FS1, FS2
        FsLocal.copy(cwd/'tests'/'BMs'/'scripts', test_dir/'qemu_cfg',
                     ["qemu_config_FS1.json",
                      "qemu_config_FS2.json",
                      "qemu_config_scapy_fs3.json"])

        # copy common pytest fixtures
        FsLocal.copy(cwd.joinpath('tests', 'conftest.py'), test_dir)

        # pytest test files
        FsLocal.copy(cwd.joinpath('tests', 'BMs', 'pytatoo'), test_dir)


if __name__ == '__main__':
    main()
