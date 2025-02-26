#!/usr/bin/env python3
""" unit test setup """
# precondition: primary packages are build with conan
# ********************************************************************************************************************
# *                                                                                                                  *
# * COPYRIGHT RESERVED, Robert Bosch GmbH, 2023. All rights reserved.                                                *
# * The reproduction, distribution and utilization of this document as well as the communication of its contents to  *
# * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.   *
# * All rights reserved in the event of the grant of a patent, utility model or design.                              *
# *                                                                                                                  *
# ********************************************************************************************************************

import logging
import os
import sys
import glob
from pathlib import Path
from typing import List
from pytatoo import FsLocal, SetupUnitTest, TargetImageBuilder

sys.path.append(str(Path(__file__).resolve().parent.parent.parent.parent))
import conanfile_daemon_requirements

LOGGER: logging.Logger = logging.getLogger(__name__)
PROJECT_PATH = Path(__file__).resolve().parent.parent.parent.parent

#
# list all conan runtime dependencies needed on the target
#
conan_runtime_dependencies: List[str] = [
    conanfile_daemon_requirements.core_types,
    conanfile_daemon_requirements.exm_stateclient_lib,
    conanfile_daemon_requirements.execution_manager_configuration,
    conanfile_daemon_requirements.googletest_vrte,
    conanfile_daemon_requirements.flatcfg_lib,
    conanfile_daemon_requirements.ctc
]
class StmSetupUnitTests(SetupUnitTest):
    """ Setup unit tests implementation. """

    """
    Search for files via pattern
    :param search_dir: Folder to search for files accepts wildcard for extension
    :returns: List of files
    """
    def _get_files_via_pattern(self, search_dir):

        LOGGER.info( "Searching for: %s ", str( search_dir ))
        files = glob.glob(str(search_dir))
        files_filtered = []
        for selected_file in files:
            files_filtered.append(selected_file)
        return files_filtered

    def _assemble_test_image_fs_extra_directory(self,test_image_fs_extra_directory):

        source_build = self.paths.cwd/'_build'

        # libs
        dest_lib = test_image_fs_extra_directory/'tests'/'UT'/'lib'
        for lib in self._get_files_via_pattern( source_build /'lib'/'*.so'):
            FsLocal.copy(lib, dest_lib)

        for lib in self._get_files_via_pattern( source_build /'_ut_lib'/'*.so'):
            FsLocal.copy(lib, dest_lib)

        for lib in self._get_files_via_pattern( source_build /'tests'/'*.so'):
            FsLocal.copy(lib, dest_lib)

        # ut binaries
        list_of_unit_tests = []
        dest_ut = test_image_fs_extra_directory/'tests'/'ut'
        for ut_binary in self._get_files_via_pattern( source_build /'VRTE_UT'/'**'/'*_UT'):
            list_of_unit_tests.append(ut_binary)
            folderPath =  os.path.basename(str(ut_binary)).replace("_UT", "")
            FsLocal.copy(ut_binary, dest_ut/folderPath)

        if len(list_of_unit_tests) == 0:
            raise RuntimeError('No UTs available to test!')

        dest_scripts = test_image_fs_extra_directory/'tests'
        FsLocal.copy(PROJECT_PATH/'tests'/'VRTE_UT'/'scripts'/'run_tests.sh', dest_scripts)

    def _is_pipeline_build():
        return os.getenv('AZURE_DEVOPS_EXT_PAT') != None

    def execute(self):
        """ Setup method """
        LOGGER.info('Setting up STM unit tests.')

        # create folder containing extra files that shall be stored on the target
        test_image_fs_extra_directory: Path = self.paths.cwd.joinpath('_ut_fs_extra')
        FsLocal.create_directory(test_image_fs_extra_directory)

        # construct target test image object
        target_image_builder: TargetImageBuilder = TargetImageBuilder(
            build_artifact_directory=self.paths.cwd.joinpath('_ut_image'),
            filesystem_extra_directory=test_image_fs_extra_directory,
            additional_packages=conan_runtime_dependencies,
            tool_base_directory=self.paths.cwd.joinpath('_ut_tools')
        )

        if self.arguments.get_argument('command') in ['all', 'install']:
            # Use pytatoo to install tooling, i.e. run conan install command.
            LOGGER.info('install tooling')
            target_image_builder.install()

        if self.arguments.get_argument('command') in ['all', 'image', 'image+assembly']:
            # Build the target test image. Everything which needs to
            # be on the qemu target image has to be copied to the
            # test_image_fs_extra_directory after that target_image_builder.create()
            # can be called.
            LOGGER.info('build target test image')
            self._assemble_test_image_fs_extra_directory(test_image_fs_extra_directory)
            target_image_builder.create()

        if self.arguments.get_argument('command') in ['all', 'assembly', 'image+assembly']:
            # Assemble all artifacts needed for the test execution in ut_dir folder.
            # The ut_dir folder can be mounted in the ut docker-image for
            # manual execution of tests.
            LOGGER.info('Assemble test artifacts')

            ut_dir = self.paths.cwd/'_ut'

            # copy UT test execution entry point script
            FsLocal.copy(PROJECT_PATH/'tests'/'VRTE_UT'/'scripts'/'ut_run.py', ut_dir)

            # extract the images produced by JSPL to ut_dir
            target_image_builder.copy_target_image_files(ut_dir)

            # qemu_config.json for QEMU startup
            FsLocal.copy(PROJECT_PATH/'tests'/'VRTE_UT'/'scripts'/'qemu-config.json', ut_dir)

            # qemu_config.json for QEMU startup
            FsLocal.copy(PROJECT_PATH/'tests'/'VRTE_UT'/'scripts'/'start_qemu.py', ut_dir)

if __name__ == '__main__':
    StmSetupUnitTests().ara_dev_execute()
