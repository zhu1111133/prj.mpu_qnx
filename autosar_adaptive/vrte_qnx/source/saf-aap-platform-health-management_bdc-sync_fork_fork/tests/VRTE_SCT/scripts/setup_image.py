""" Setup Component Test image and tests """
# ********************************************************************************************************************
# * copyright (c) 2022-2023, Robert Bosch GmbH and ETAS GmbH. All rights reserved.                                   *
# *                                                                                                                  *
# * The reproduction, distribution and utilization of this file as                                                   *
# * well as the communication of its contents to others without express                                              *
# * authorization is prohibited. Offenders will be held liable for the                                               *
# * payment of damages. All rights reserved in the event of the grant                                                *
# * of a patent, utility model or design.                                                                            *
# ********************************************************************************************************************

import sys
import logging
from pathlib import Path
from pytatoo import FsLocal, SetupComponentTest, TargetImageBuilder

sys.path.append(str(Path.cwd()))
from conanfile_phm_constants import comptest_runtime_dependencies, comptest_runtime_dependencies_linux_only
sys.path.append(str(Path.cwd().joinpath("tests")))
from setup_env import setup_env

LOGGER: logging.Logger = logging.getLogger(__name__)
logging.basicConfig(level="INFO")

class PhmSetupComponentTests(SetupComponentTest):
    """ Class for setting up PHM component tests.
    Main tasks can also be triggered individually via command line argument:
    - install:  Fetch runtime dependencies
    - image:    Create test image
    - assembly: Assemble files for test execution
    """

    def __init__(self):
        super().__init__()
        self.arguments.add_argument('s' , 'sanitize', nargs='*', choices=["thread", "address", "undefined", "none"], 
                                    help='Execute binaries with compiler sanitizer libraries in LD_LIBRARY_PATH', default='none')

    def __assemble_test_image_fs_extra_directory(self, test_image_fs_extra_directory):
        """ Assemble the extra files/folders to add to the image. """
        copy_paths = []
        copy_paths.append(Path.cwd().joinpath('_bin', 'tests'))
        if "Linux" in self.arguments.get_argument('domain'):
            copy_paths.append(Path.cwd().joinpath('tools', 'debug', 'debug_apps'))
        setup_env(self.arguments.get_argument('sanitize'), test_image_fs_extra_directory)

        for path in copy_paths:
            FsLocal.copy(path, test_image_fs_extra_directory)

    def execute(self):
        """ Setup method. """
        LOGGER.info('Setting up PHM component test.')

        # Extend runtime dependencies
        conan_runtime_dependencies = comptest_runtime_dependencies
        variant = self.arguments.get_argument('variant')
        if "linux" in variant.lower():
            conan_runtime_dependencies.extend(comptest_runtime_dependencies_linux_only)

        # Create folder containing extra files that shall be stored on the target.
        test_image_fs_extra_directory: Path = self.paths.cwd.joinpath('_ct_fs_extra')
        FsLocal.create_directory(test_image_fs_extra_directory)

        # Construct target test image object using pytatoo framework.
        target_image_builder: TargetImageBuilder = TargetImageBuilder(
            build_artifact_directory=self.paths.cwd.joinpath('_ct_image'),
            filesystem_extra_directory=test_image_fs_extra_directory,
            additional_packages=conan_runtime_dependencies,
            tool_base_directory=self.paths.cwd.joinpath('_ct_tools')
        )

        if self.arguments.get_argument('command') in ['all', 'install']:
            # Use pytatoo to install tooling, i.e. run conan install command.
            LOGGER.info('Install tooling.')
            target_image_builder.install()

        if self.arguments.get_argument('command') in ['all', 'image', 'image+assembly']:
            # Build the target test image. Everything which needs to
            # be on the qemu target image has to be copied to the
            # test_image_fs_extra_directory after that target_image_builder.create()
            # can be called.
            LOGGER.info('Build target test image.')
            self.__assemble_test_image_fs_extra_directory(test_image_fs_extra_directory)
            target_image_builder.create()

        if self.arguments.get_argument('command') in ['all', 'assembly', 'image+assembly']:
            # Assemble all artifacts needed for the test execution in Paths().component_test_executable_path folder.
            LOGGER.info('Assemble test artifacts.')

            # Extract the images produced by JSPL to Paths().component_test_executable_path.
            target_image_builder.copy_target_image_files(self.paths.component_test_executable_path)

            # Store variant data for later use in conftest.py
            # variant_management.store(self.paths.component_test_executable_path)

            # qemu_config.json for QEMU startup
            FsLocal.copy(Path.cwd().joinpath('tests', 'VRTE_SCT', 'scripts', 'qemu-config.json'), self.paths.component_test_executable_path)
            FsLocal.copy(Path.cwd().joinpath('tests', 'conftest.py'), self.paths.component_test_executable_path)

            # pytest test files
            FsLocal.copy(Path.cwd().joinpath('tests', 'VRTE_SCT', 'pytest'), self.paths.component_test_executable_path)

        # Target info not used here, added for demo purposes.
        target_info = self.variant_data.target_info
        LOGGER.info('OS: %s v%s', target_info.operating_system.name, target_info.operating_system.version)
        LOGGER.info('Architecture: %s', target_info.architecture)


if __name__ == '__main__':
    PhmSetupComponentTests().ara_dev_execute()
