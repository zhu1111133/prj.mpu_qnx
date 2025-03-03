""" robustness test setup """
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

from pytatoo.target import TargetImageBuilder
from pytatoo.fs import FsLocal
from pytatoo.util import Util
from pytatoo.variants import Variants
from pytatoo import SetupBinaryTest as SetupRobustnessTest
sys.path.append(os.path.dirname(os.path.dirname((os.path.dirname(__file__)))))
import pytatoo_common
sys.path.append(os.path.dirname(os.path.dirname(os.path.dirname(os.path.dirname(__file__)))))
from conanfile_someip_base import DsomeipBaseConan


LOGGER: logging.Logger = logging.getLogger(__name__)
CONAN_USER = 'vrte-ci'





#
# list all conan runtime dependencies needed on the target
#
conan_runtime_dependencies = DsomeipBaseConan.rt_runtime_requirements

conan_lockable_packages = conan_runtime_dependencies[1:]

class ComSomeipSetupRobustnessTests(SetupRobustnessTest):
    def __assemble_test_image_fs_extra_directory(self, variant_management, test_image_fs_extra_directory):
        cwd = Path.cwd()

        startup_test_sh_source = cwd/'tests'/'RTs'/'scripts'/variant_management.variant_data.variant/variant_management.variant_data.domain/'startup_test.sh'
        FsLocal.copy(startup_test_sh_source, test_image_fs_extra_directory/'etc')

        shell_settings_sh_source = cwd/'tests'/'RTs'/'scripts'/variant_management.variant_data.variant/variant_management.variant_data.domain/'shell_settings.sh'
        FsLocal.copy(shell_settings_sh_source, test_image_fs_extra_directory/'etc')

        FsLocal.copy(
            cwd/'_bin'/'rb-com'/'bin',
            test_image_fs_extra_directory,
        )
        pytatoo_common.copy_common_libs(test_image_fs_extra_directory/'lib')
        FsLocal.copy(
            cwd/'_bin'/'lib',
            test_image_fs_extra_directory,
        )
        FsLocal.copy(
            cwd/'_bin'/'share',
            test_image_fs_extra_directory,
        )
        FsLocal.copy(
            cwd/'tests'/'common'/'keystore',
            test_image_fs_extra_directory/'etc'/'config')

    def execute(self):
        print('dsomeip robustness test')
        print('')

        args: argparse.Namespace = Util.parse_arguments()
        # read variant data
        variant_management: Variants = Variants()
        variant_management.load_from_profiles_path(profiles_path = Path(args.profiles_path), variant = args.variant, domain = args.domain)

        cwd = Path.cwd()

        # create folder containing extra files that shall be stored on the target
        test_image_fs_extra_directory: Path = cwd/'_rt_fs_extra'
        FsLocal.create_directory(test_image_fs_extra_directory)

        # construct target test image object
        target_image_builder: TargetImageBuilder = TargetImageBuilder(
            build_artifact_directory=cwd/'_rt_image',
            filesystem_extra_directory=test_image_fs_extra_directory,
            additional_packages=conan_runtime_dependencies,
            tool_base_directory=cwd/'_rt_tools'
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
            self.__assemble_test_image_fs_extra_directory(variant_management, test_image_fs_extra_directory)
            target_image_builder.create()

        if args.command in ['all', 'assembly', 'image+assembly']:
            # Assemble all artifacts needed for the test execution in test_dir folder.
            # The test_dir folder can be mounted in the rt docker-image for
            # manual execution of tests.
            LOGGER.info('assemble test artifacts')

            test_dir = cwd/'_rt'
            FsLocal.create_directory(test_dir)

            # store variant data for later use in rt_run.py
            variant_management.store(test_dir)

            # extract the images produced by JSPL to rt_dir
            target_image_builder.copy_target_image_files(test_dir)

            # qemu_config.json for QEMU startup
            FsLocal.copy(cwd.joinpath('tests', 'RTs', 'scripts', 'qemu_config_FS1.json'), test_dir)
            FsLocal.copy(cwd.joinpath('tests', 'RTs', 'scripts', 'qemu_config_FS2.json'), test_dir)
            # copy common pytest fixtures
            FsLocal.copy(cwd.joinpath('tests', 'conftest.py'), test_dir)


        # target info not used here, added for demo purposes
        target_info = variant_management.variant_data.target_info
        LOGGER.info('os: %s v%s', target_info.operating_system.name, target_info.operating_system.version)
        LOGGER.info('architecture: %s', target_info.architecture)


def main():
    """ main """
    ComSomeipSetupRobustnessTests().ara_dev_execute()

if __name__ == '__main__':
    main()
