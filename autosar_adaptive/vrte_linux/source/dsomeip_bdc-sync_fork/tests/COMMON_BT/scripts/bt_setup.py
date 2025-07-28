""" binary test setup """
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
from typing import List
import glob
import shutil
import os
import sys

from pytatoo.target_test_image import TargetTestImage
from pytatoo.util import Util
from pytatoo.variant_management import VariantManagement
sys.path.append(os.path.dirname(os.path.dirname((os.path.dirname(__file__)))))
import pytatoo_common


LOGGER: logging.Logger = logging.getLogger(__name__)
CONAN_USER = 'vrte-ci'





#
# list all conan runtime dependencies needed on the target
#
conan_runtime_dependencies: List[str] = [
    "com-someip/current@pipeline/build",
    "core-types/1.4.6@vrte-ci-prj4/stable",
    "log-framework-if/4.0.9-rc.1@vrte-ci-prj4/prerelease",
    "exm-executionclient-lib/5.0.11-rc.1@vrte-ci-prj4/prerelease",
    "secoc-lib/5.1.0-rc.1@vrte-ci-prj4/prerelease",
    "flatcfg-lib/4.0.4@vrte-ci-prj4/stable",
    'googletest-vrte/1.12.3@vrte-ci-prj4/stable',
]


def assemble_test_image_fs_extra_directory(variant_management, test_image_fs_extra_directory):
    cwd = Path.cwd()

    startup_test_sh_source = cwd/'tests'/'COMMON_BT'/'scripts'/variant_management.variant_data.variant/variant_management.variant_data.domain/'startup_test.sh'
    Util.copy(startup_test_sh_source, test_image_fs_extra_directory/'etc')

    shell_settings_sh_source = cwd/'tests'/'COMMON_BT'/'scripts'/variant_management.variant_data.variant/variant_management.variant_data.domain/'shell_settings.sh'
    Util.copy(shell_settings_sh_source, test_image_fs_extra_directory/'etc')

    Util.copy(
        cwd/'_bin'/'rb-com'/'bin',
        test_image_fs_extra_directory,
    )
    pytatoo_common.copy_common_libs(test_image_fs_extra_directory/'lib')
    Util.copy(
        cwd/'_bin'/'lib',
        test_image_fs_extra_directory,
    )
    #Util.copy(
        #cwd/'_build'/'lib'/'libcom-communication-manager.so',
        #test_image_fs_extra_directory/'lib',
    #)
    #Util.copy(
        #cwd/'_build'/'lib'/'libpipc.so',
        #test_image_fs_extra_directory/'lib',
    #)    
    Util.copy(
        cwd/'_bin'/'share',
        test_image_fs_extra_directory,
    )
    Util.copy(
        cwd/'tests'/'common'/'keystore',
        test_image_fs_extra_directory/'etc'/'config')


def main():
    """ main """
    print('com-aap-communication-manager binary test')
    print('')

    args: argparse.Namespace = Util.parse_arguments()
    # read variant data
    variant_management: VariantManagement = VariantManagement(Path(args.profiles_path), args.variant, args.domain)

    cwd = Path.cwd()

    # create folder containing extra files that shall be stored on the target
    test_image_fs_extra_directory: Path = cwd/'_bt_fs_extra'
    Util.create_directory(test_image_fs_extra_directory)

    # construct target test image object
    target_test_image: TargetTestImage = TargetTestImage(
        variant_data=variant_management.variant_data,
        build_artifact_directory=cwd/'_bt_image',
        filesystem_extra_directory=test_image_fs_extra_directory,
        additional_packages=conan_runtime_dependencies,
        tool_base_directory=cwd/'_bt_tools'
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
        assemble_test_image_fs_extra_directory(variant_management, test_image_fs_extra_directory)
        target_test_image.create()

    if args.command in ['all', 'assembly', 'image+assembly']:
        # Assemble all artifacts needed for the test execution in test_dir folder.
        # The test_dir folder can be mounted in the bt docker-image for
        # manual execution of tests.
        LOGGER.info('assemble test artifacts')

        test_dir = cwd/'_bt'
        Util.create_directory(test_dir)

        # store variant data for later use in bt_run.py
        variant_management.store(test_dir)

        # extract the images produced by JSPL to bt_dir
        target_test_image.copy_target_image_files(test_dir)

        # qemu_config.json for QEMU startup
        Util.copy(cwd.joinpath('tests', 'COMMON_BT', 'scripts', 'qemu_config_FS1.json'), test_dir)
        Util.copy(cwd.joinpath('tests', 'COMMON_BT', 'scripts', 'qemu_config_FS2.json'), test_dir)
        # copy BT (int) specific pytest fixtures
        Util.copy(cwd.joinpath('tests', 'COMMON_BT', 'int', 'conftest.py'), test_dir.joinpath('py_tests'))
        # copy common pytest fixtures
        Util.copy(cwd.joinpath('tests', 'conftest.py'), test_dir)

        # pytest test files
        Util.copy(cwd.joinpath('tests', 'COMMON_BT', 'int', 'py_tests'), test_dir)

    # target info not used here, added for demo purposes
    target_info = variant_management.target_info
    LOGGER.info('os: %s v%s', target_info.operating_system.name, target_info.operating_system.version)
    LOGGER.info('architecture: %s', target_info.architecture)

if __name__ == '__main__':
    main()
