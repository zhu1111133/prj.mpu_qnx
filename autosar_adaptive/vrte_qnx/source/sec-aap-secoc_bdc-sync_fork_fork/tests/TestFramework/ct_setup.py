""" CT test framework setup """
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
import sys
from asyncio.log import logger
from pathlib import Path
from asyncio.log import logging
from pytatoo.target.target_image_builder import TargetImageBuilder
from pytatoo.fs.fs_local import FsLocal
from pytatoo.util import Util
from pytatoo.variants import Variants
from pytatoo import FsLocal, SetupComponentTest, TargetImageBuilder
from conanfile_constants import SecocBaseConan

#CONAN_SETTINGS = Util.dynamic_class_loader('conanfile_constants.SecocBaseConan', Path(__file__).parent.parent.parent.resolve())

LOGGER: logging.Logger = logging.getLogger(__name__)
sys.path.append(str(Path.cwd()))
# binaries which shall be ignored
BINS_TO_REMOVE = [
    "ct_to_remove_CT",
]

# libraries which shall be ignored
LIBS_TO_REMOVE = [
    "lib_to_remove.so",
]

class SecOCSetupComponentTests(SetupComponentTest):

    def assemble_test_image_fs_extra_directory(
        self, test_image_fs_extra_directory
    ):
        # dont know the purpose of this startup script!
        startup_test_sh_source = self.paths.cwd.joinpath('tests','TestFramework',
            self.variant_data.domain, 'startup_test.sh')
        FsLocal.copy(startup_test_sh_source, test_image_fs_extra_directory / "share" / "etc")
        FsLocal.copy(self.paths.cwd.joinpath('_bin', 'share'), test_image_fs_extra_directory.joinpath('_bin'))

    def execute(self):

        # Create folder containing extra files that shall be stored on the target.
        test_image_fs_extra_directory: Path = self.paths.cwd.joinpath('_ct_fs_extra')
        FsLocal.create_directory(test_image_fs_extra_directory)
        

        # construct target test image object
        target_image_builder: TargetImageBuilder = TargetImageBuilder(
            build_artifact_directory=self.paths.cwd.joinpath('_ct_image'),
            filesystem_extra_directory=test_image_fs_extra_directory,
            additional_packages=SecocBaseConan.comptest_runtime_dependencies,
            tool_base_directory=self.paths.cwd.joinpath('_ct_tools')
        )

        if self.arguments.get_argument('command') in ['all', 'install']:
            # install tooling
            logger.info("install tooling")
            target_image_builder.install()

        if self.arguments.get_argument('command') in ['all', 'image', 'image+assembly']:
            # Build the target test image. Everything which needs to
            # be on the qemu target image has to be copied to the
            # test_image_fs_extra_directory after that target_image_builder.create()
            # can be called.
            logger.info("build target test image")
            self.assemble_test_image_fs_extra_directory(test_image_fs_extra_directory)
            target_image_builder.create()

        if self.arguments.get_argument('command') in ['all', 'assembly', 'image+assembly']:            
            # Assemble all artifacts needed for the test execution in SHRDIR folder.
            # The SHRDIR folder can be mounted in the bt docker-image for
            # manual execution of tests.
            LOGGER.info("assemble test artifacts")

            # extract the images produced by JSPL to ct_test_executable_path
            target_image_builder.copy_target_image_files(self.paths.component_test_executable_path)

            ##########################################
            # Alternative 1: Pytest (without fixtures)
            # Simpler approach
            ##########################################
            # qemu_config.json for QEMU startup
            # pytest test files
            FsLocal.copy(self.paths.cwd.joinpath('tests', 'VRTE_SCT', 'scripts', 'qemu-config.json'), self.paths.component_test_executable_path)
            FsLocal.copy(self.paths.cwd.joinpath('tests', 'TestFramework','test_SCT.py'), self.paths.component_test_executable_path)
            FsLocal.copy(self.paths.cwd.joinpath('tests', 'TestFramework','ct_run.py'), self.paths.component_test_executable_path)

            # target info not used here, added for demo purposes
            target_info = self.variant_data.target_info
            LOGGER.info('OS: %s v%s', target_info.operating_system.name, target_info.operating_system.version)
            LOGGER.info('Architecture: %s', target_info.architecture)


if __name__ == "__main__":
    SecOCSetupComponentTests().ara_dev_execute()
