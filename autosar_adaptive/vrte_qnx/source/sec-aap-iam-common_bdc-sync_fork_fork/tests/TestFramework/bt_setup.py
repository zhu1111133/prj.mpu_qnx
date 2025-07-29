# @copyright (c) 2024 ETAS GmbH . All rights reserved.
"""The binary test setup script.

    Precondition: Primary packages are build with Conan.
"""

import argparse
import logging
import shutil
from pathlib import Path
from typing import List
from pytatoo.target.target_image_builder import TargetImageBuilder
from pytatoo.util import Util
from pytatoo.variants import Variants
from pytatoo.fs.fs_local import FsLocal
from pytatoo import FsLocal, SetupBinaryTest, TargetImageBuilder, Util

CONAN_SETTINGS = Util.dynamic_class_loader('conan_settings.ConanIAMSettings', Path(__file__).parent.parent.parent.resolve())

LOGGER: logging.Logger = logging.getLogger(__name__)

# binaries which shall be ignored
BINS_TO_REMOVE = [
    "bt_to_remove_BT",
]

# libraries which shall be ignored
LIBS_TO_REMOVE = [
    "lib_to_remove.so",
]


class IamSetupBinaryTests(SetupBinaryTest):
    def assemble_test_image_fs_extra_directory(
        self, test_image_fs_extra_directory
    ):
        # HINT: Add your own files to copy to the target.
        # dont know the purpose of this startup script!
        startup_test_sh_source = self.paths.cwd.joinpath('tests', 'VRTE_BT', 'scripts', 
            self.variant_data.domain, 'startup_test.sh')
        # Prepare files and folders using pytatoo framework.
        FsLocal.copy(startup_test_sh_source, test_image_fs_extra_directory / "share" / "etc")
        FsLocal.copy(self.paths.cwd.joinpath('_bin', 'lib'), test_image_fs_extra_directory.joinpath('_bin'))
        FsLocal.copy(self.paths.cwd.joinpath('_bin', 'share'), test_image_fs_extra_directory.joinpath('_bin'))
        

    def execute(self):
        """Setup method."""

        # create folder containing extra files that shall be stored on the target
        test_image_fs_extra_directory: Path = self.paths.cwd.joinpath('_bt_fs_extra')
        FsLocal.create_directory(test_image_fs_extra_directory)

        # construct target test image object
        target_image_builder: TargetImageBuilder = TargetImageBuilder(
            build_artifact_directory=self.paths.cwd.joinpath('_bt_image'),
            filesystem_extra_directory=test_image_fs_extra_directory,
            additional_packages=CONAN_SETTINGS.binarytest_runtime_dependencies,
            tool_base_directory=self.paths.cwd.joinpath('_bt_tools')
        )

        if self.arguments.get_argument('command') in ['all', 'install']:
            # install tooling
            LOGGER.info("install tooling")
            target_image_builder.install()

        if self.arguments.get_argument('command') in ['all', 'image', 'image+assembly']:
            # Build the target test image. Everything which needs to
            # be on the qemu target image has to be copied to the
            # test_image_fs_extra_directory after that target_test_image.create()
            # can be called.
            LOGGER.info("build target test image")
            self.assemble_test_image_fs_extra_directory(test_image_fs_extra_directory)
            target_image_builder.create()
            
        if self.arguments.get_argument('command') in ['all', 'assembly', 'image+assembly']:            
           # Assemble all artifacts needed for the test execution in Paths().binary_test_executable_path folder.
            LOGGER.info("assemble test artifacts")

            # extract the images produced by JSPL to binary_test_executable_path
            target_image_builder.copy_target_image_files(self.paths.binary_test_executable_path)

            ##########################################
            # Alternative 1: Pytest (without fixtures)
            # Simpler approach
            ##########################################
            # qemu_config.json for QEMU startup
            # pytest test files
            FsLocal.copy(self.paths.cwd.joinpath('tests', 'VRTE_BT', 'scripts', 'qemu-config.json'), self.paths.binary_test_executable_path)
            FsLocal.copy(self.paths.cwd.joinpath('tests', 'TestFramework','test_BT.py'), self.paths.binary_test_executable_path)
            FsLocal.copy(self.paths.cwd.joinpath('tests', 'TestFramework','bt_run.py'), self.paths.binary_test_executable_path)

            # target info not used here, added for demo purposes
            target_info = self.variant_data.target_info
            LOGGER.info('OS: %s v%s', target_info.operating_system.name, target_info.operating_system.version)
            LOGGER.info('Architecture: %s', target_info.architecture)


if __name__ == '__main__':
    IamSetupBinaryTests().ara_dev_execute()
