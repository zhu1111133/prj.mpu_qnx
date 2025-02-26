#!/usr/bin/env python3
""" component test setup """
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
import glob
import sys
import os
from pathlib import Path
from typing import List
from pytatoo import FsLocal, SetupComponentTest, TargetImageBuilder, Util
sys.path.append(str(Path(__file__).resolve().parent.parent.parent.parent))
import conanfile_daemon_requirements

LOGGER: logging.Logger = logging.getLogger(__name__)
PROJECT_PATH = Path(__file__).resolve().parent.parent.parent.parent

#
# list all conan runtime dependencies needed on the target
#
conan_runtime_dependencies: List[str] = [
    conanfile_daemon_requirements.flatcfg_lib,
    conanfile_daemon_requirements.exm_executionclient_lib,
    conanfile_daemon_requirements.exm_stateclient_lib,
    conanfile_daemon_requirements.per_lib,
    conanfile_daemon_requirements.googletest_vrte,
    conanfile_daemon_requirements.core_types,
]
class StmSetupComponentTests(SetupComponentTest):
    """ Setup component tests implementation. """
    def _get_files_via_pattern(self, f_Dir ):
        files = glob.glob(str(f_Dir))
        filesFilter = []
        for file in files:
            filesFilter.append(file)
        return filesFilter

    def _assemble_test_image_fs_extra_directory(self, test_image_fs_extra_directory):

        cwd = Path.cwd()

        # startup file "startup_test.sh"
        startup_test_sh_source = PROJECT_PATH/'tests'/'VRTE_CT'/'scripts'/'startup_test.sh'
        FsLocal.copy(startup_test_sh_source, test_image_fs_extra_directory/'etc')

        source_build = cwd/'_build'
        source_tests = cwd/'tests'

        dest_ct = test_image_fs_extra_directory/'tests'/'ct'
        for ct_binary in self._get_files_via_pattern( source_build /'VRTE_CT'/'**'/'*_CT'):
            folderPath =  os.path.basename(str(ct_binary)).replace("_CT", "")
            FsLocal.copy(ct_binary, dest_ct/folderPath)

            for lib in self._get_files_via_pattern( source_build /'_ct_lib'/os.path.basename(str(ct_binary))/'*.so'):
                FsLocal.copy(lib, dest_ct/folderPath)

        dest_scripts = test_image_fs_extra_directory/'tests'
        FsLocal.copy(PROJECT_PATH/'tests'/'VRTE_CT'/'scripts'/'run_tests.sh', dest_scripts)

        # ecucfg_path = test_image_fs_extra_directory/'stm-project'/'test'/'etc'/'ecu-cfg'
        ecucfg_path = test_image_fs_extra_directory/'test'/'stm-project'/'etc'/'ecu-cfg'
        FsLocal.copy(PROJECT_PATH/'tests'/'VRTE_CT'/'config'/'comclient_rb_stm__prp_class1_SWCL_flatcfg.bin', ecucfg_path)
        FsLocal.copy(PROJECT_PATH/'tests'/'VRTE_CT'/'config'/'libaradiag_rb_stm__prp_class1_SWCL_flatcfg.bin', ecucfg_path)
        FsLocal.copy(PROJECT_PATH/'tests'/'VRTE_CT'/'config'/'log_rb_stm__prp_class1_SWCL_flatcfg.bin', ecucfg_path)
        FsLocal.copy(PROJECT_PATH/'tests'/'VRTE_CT'/'config'/'phm_rb_stm__prp_class1_SWCL_flatcfg.bin', ecucfg_path)
        FsLocal.copy(PROJECT_PATH/'tests'/'VRTE_CT'/'config'/'stm__prp_class1_SWCL_flatcfg.bin', ecucfg_path)
        FsLocal.copy(PROJECT_PATH/'tests'/'VRTE_CT'/'config'/'str_rb_stm__prp_class1_SWCL_flatcfg.bin', ecucfg_path)

    def _is_pipeline_build():
        return os.getenv('AZURE_DEVOPS_EXT_PAT') != None

    def execute(self):
        """ Setup method """
        LOGGER.info('Setting up STM component tests.')
        cwd = Path.cwd()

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
            self._assemble_test_image_fs_extra_directory(test_image_fs_extra_directory)
            target_image_builder.create()

        if self.arguments.get_argument('command') in ['all', 'assembly', 'image+assembly']:
            # Assemble all artifacts needed for the test execution in ct_dir folder.
            # The ct_dir folder can be mounted in the ct docker-image for
            # manual execution of tests.
            LOGGER.info('assemble test artifacts')

            ct_dir = cwd/'_ct'

            # copy CT test execution entry point script
            FsLocal.copy(PROJECT_PATH/'tests'/'VRTE_CT'/'scripts'/'ct_run.py', ct_dir)

            # extract the images produced by JSPL to ct_dir
            target_image_builder.copy_target_image_files(ct_dir)

            # qemu_config.json for QEMU startup
            FsLocal.copy(PROJECT_PATH/'tests'/'VRTE_CT'/'scripts'/'qemu-config.json', ct_dir)

            FsLocal.copy(PROJECT_PATH/'tests'/'VRTE_CT'/'scripts'/'start_qemu.py', ct_dir)

if __name__ == '__main__':
    StmSetupComponentTests().ara_dev_execute()
