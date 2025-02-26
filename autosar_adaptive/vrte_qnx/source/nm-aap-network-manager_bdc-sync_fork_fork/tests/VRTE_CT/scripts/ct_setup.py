""" Component test setup """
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
from pathlib import Path
from typing import List
from pytatoo.target.target_image_builder import TargetImageBuilder
from pytatoo.util import Util
from pytatoo.variants import Variants
from pytatoo.fs.fs_local import FsLocal
from pytatoo.test.setup_ct import SetupComponentTest
import os
import sys
sys.path.append(os.path.dirname(os.path.dirname(os.path.dirname(os.path.dirname(__file__)))))
from conan_requirements import *

LOGGER: logging.Logger = logging.getLogger(__name__)


#
# list all conan runtime dependencies needed on the target
#
conan_runtime_dependencies: List[str] = [
    core_types_requirement,
    com_communication_manager_requirement,
    log_framework_if_requirement,
    exm_executionclient_lib_requirement,
    flatcfg_lib_requirement,
    googletest_vrte_requirement,
]

# binaries which shall be ignored
BINS_TO_REMOVE = [
    'ct_to_remove_CT',
]

# libraries which shall be ignored
LIBS_TO_REMOVE = [
    'lib_to_remove.so',
]

class NmSetupComponentTests(SetupComponentTest):
    """ Setup component tests implementation. """

## Search for files via pattern
#
# \param[in] dir          -- folder to search for files
# \param[in] file_pattern -- pattern used to select files from a given folder
#                            use "**/..." for recursive
# \param[in] exclude_list -- files to exclude
# \return list of files (without excluded ones)
    def __get_files_via_pattern( self, dir, file_pattern, exclude_list ):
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


    def __assemble_test_image_fs_extra_directory(self, test_image_fs_extra_directory):
        cwd = self.paths.cwd

        # startup file "startup_test.sh"
        startup_test_sh_source = cwd/'tests'/'VRTE_CT'/'scripts'/ \
            self._variants.variant_data.domain/'startup_test.sh'
        FsLocal.copy(startup_test_sh_source, test_image_fs_extra_directory/'etc')

        shell_settings_sh_source = cwd/'tests'/'VRTE_CT'/'scripts'/ \
            self._variants.variant_data.domain/'shell_settings.sh'
        FsLocal.copy(shell_settings_sh_source, test_image_fs_extra_directory/'etc')

        # copy VRTE_CT with needed libs to test_image_fs_extra_directory
        source_build = cwd.joinpath('_build')
        source_bin = cwd.joinpath('_bin')
        source_tests = cwd.joinpath('tests')
        source_tool = cwd.joinpath('_ct_tools')

        # libs (i.e. libctchota.so)
        dest_lib = test_image_fs_extra_directory/'lib'
        for lib in self.__get_files_via_pattern( source_build / 'lib', '*.so', LIBS_TO_REMOVE ):
            LOGGER.info( lib )
            FsLocal.copy(lib, dest_lib)

        # VRTE_CT
        FsLocal.copy(
            cwd/'_bin'/'share'/'tests'/'VRTE_CT',
            test_image_fs_extra_directory/'share'/'tests',
        )

    def execute(self):
        """ Setup method. """

        cwd = self.paths.cwd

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

        if self.arguments.get_argument('command') in ['all', 'install']:
            # install tooling
            LOGGER.info('install tooling')
            target_image_builder.install()

        if self.arguments.get_argument('command') in ['all', 'image', 'image+assembly']:
            # Build the target test image. Everything which needs to
            # be on the qemu target image has to be copied to the
            # test_image_fs_extra_directory after that target_image_builder.create()
            # can be called.
            LOGGER.info('build target test image')
            self.__assemble_test_image_fs_extra_directory(
                test_image_fs_extra_directory)
            target_image_builder.create()

        if self.arguments.get_argument('command') in ['all', 'assembly', 'image+assembly']:
            # Assemble all artifacts needed for the test execution in test_dir folder.
            # The test_dir folder can be mounted in the ct docker-image for
            # manual execution of tests.
            LOGGER.info('assemble test artifacts')

            test_dir = cwd/'_ct'
            FsLocal.create_directory(test_dir)

            # store variant data for later use in ct_run.py
            self._variants.store(test_dir)

            # extract the images produced by JSPL to test_dir
            target_image_builder.copy_target_image_files(test_dir)

            # QEMU config jsons for QEMU startup - FS1
            FsLocal.copy(cwd/'tests'/'VRTE_CT'/'scripts', test_dir/'qemu_cfg', ["qemu_config_FS1.json"])

            # copy CT test execution entry point script
            FsLocal.copy(cwd/'tests'/'VRTE_CT'/'scripts'/'ct_run.py', test_dir)

            # copy common pytest fixtures
            FsLocal.copy(cwd.joinpath('tests', 'conftest.py'), test_dir)

        # target info not used here, added for demo purposes
        target_info = self._variants.variant_data.target_info
        LOGGER.info('os: %s v%s', target_info.operating_system.name,
                    target_info.operating_system.version)
        LOGGER.info('architecture: %s', target_info.architecture)


if __name__ == '__main__':
    """ main """
    LOGGER.info('nm-network-manager component test')
    LOGGER.info('')

    NmSetupComponentTests().ara_dev_execute()
