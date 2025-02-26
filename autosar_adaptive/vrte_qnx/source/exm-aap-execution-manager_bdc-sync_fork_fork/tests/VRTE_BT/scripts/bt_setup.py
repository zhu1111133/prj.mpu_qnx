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
import sys
from pathlib import Path
from typing import List
from pytatoo.variants import VariantData, Variants

from pytatoo import FsLocal, SetupBinaryTest, TargetImageBuilder

sys.path.append(str(Path(__file__).resolve().parent.parent.parent.parent))
import conanfile_constants

LOGGER: logging.Logger = logging.getLogger(__name__)


#
# list all common conan runtime dependencies needed on any target [QNX|Linux]
#
conan_runtime_dependencies_common: List[str] = [
    # Build order level 0
    #'vrte_crc_lib/latest@vrte-ci/baselines',
    # Build order level 1
    conanfile_constants.core_types,
    conanfile_constants.pipc,
    conanfile_constants.log_dlt_lib,
    # Build order level 2
    conanfile_constants.flatcfg_lib,
    conanfile_constants.ucms_ipc,
    #'exm-executionclient-lib/latest@vrte-ci/baselines',  # <-- downloaded by log-dlt-daemon
    # Build order level 3
    conanfile_constants.log_cfg_adaptor,
    # Build order level 4
    conanfile_constants.log_dlt_daemon,
    # Build order level 5
    conanfile_constants.log_framework_if,  # <-- downloads also log-framework-core
    #'per-lib/latest@vrte-ci/baselines',
    conanfile_constants.phm_lib,
    # Build order level 6
    #'com-communication-manager/latest@vrte-ci/baselines',
    conanfile_constants.googletest_vrte


    # # Build order level 0
    # #'vrte_crc_lib/latest@vrte-ci/baselines',
    # # Build order level 1
    # conanfile_constants.core_types,
    # #'safe-json-parser-lib/latest@vrte-ci/baselines',     # <-- downloaded by log-dlt-daemon
    # # Build order level 2
    # conanfile_constants.flatcfg_lib,
    # conanfile_constants.ucms_ipc,
    # #'exm-executionclient-lib/latest@vrte-ci/baselines',  # <-- downloaded by log-dlt-daemon
    # # Build order level 3
    # conanfile_constants.log_cfg_adaptor,
    # # Build order level 4
    # conanfile_constants.log_dlt_daemon,
    # # Build order level 5
    # conanfile_constants.log_framework_if,  # <-- downloads also log-framework-core
    # #'per-lib/latest@vrte-ci/baselines',
    # # Build order level 6
    # #'com-communication-manager/latest@vrte-ci/baselines',
    # conanfile_constants.googletest_vrte,
]

class ExmSetupBinaryTests(SetupBinaryTest):
    """ Execute binary tests implementation. """
    #
    # list all conan runtime dependencies needed on the target
    #
    conan_runtime_dependencies_qnx_only: List[str] = [
        # conanfile_constants.prp_os_addons,   # needed for QNX security policy
    ]

    def assemble_test_image_fs_extra_directory(self, test_image_fs_extra_directory):
        """ Assemble the extra files/folders to add to the image. """
        startup_test_sh_source = self.paths.binary_test_scripts_path.joinpath(self.variant_data.target_info.operating_system.name, self.variant_data.domain, 'startup_test.sh')

        LOGGER.info(startup_test_sh_source)

        # Prepare files and folders using pytatoo framework.
        FsLocal.copy(startup_test_sh_source, test_image_fs_extra_directory.joinpath('etc'))
        # FsLocal.copy(self.paths.cwd.joinpath('_bin', 'bin'), test_image_fs_extra_directory.joinpath('bin'), ['fc-blueprint-daemon.sh', 'exm-aap-execution-manager'])

        cwd = Path.cwd()

        # coyping all _bin/test/VRTE_BT into _VRTE_BT_fs_extras with the original directory structure
        (test_image_fs_extra_directory / "tests").mkdir(
            parents=True, exist_ok=True
        )  # create the /opt/vrte/tests folder
        FsLocal.copy(
            cwd / "_bin" / "tests" / "VRTE_BT", test_image_fs_extra_directory / "tests"
        )

        # coyping all _bin/exm-aap-execution-manager into _VRTE_BT_fs_extras with the original directory structure
        FsLocal.copy(
            cwd / "_bin" / "exm-aap-execution-manager", test_image_fs_extra_directory
        )

        # coyping all _bin/lib into _VRTE_BT_fs_extras with the original directory structure
        FsLocal.copy(cwd / "_bin" / "lib", test_image_fs_extra_directory)

        # copying startup script and tests script
        FsLocal.copy(
            cwd
            / "tests"
            / "VRTE_BT"
            / "scripts"
            / self.variant_data.target_info.operating_system.name
            / self.variant_data.domain
            / "startup_test.sh",
            test_image_fs_extra_directory / "tests" / "VRTE_BT",
        )
        FsLocal.copy(
            cwd
            / "tests"
            / "VRTE_BT"
            / "scripts"
            / self.variant_data.target_info.operating_system.name
            / self.variant_data.domain
            / "test_mp_QT.sh",
            test_image_fs_extra_directory / "tests" / "VRTE_BT",
        )
        FsLocal.copy(
            cwd
            / "tests"
            / "VRTE_BT"
            / "scripts"
            / self.variant_data.target_info.operating_system.name
            / self.variant_data.domain
            / "test_daemon_QT.sh",
            test_image_fs_extra_directory / "tests" / "VRTE_BT",
        )

        FsLocal.copy(
            cwd
            / "tests"
            / "VRTE_BT"
            / "scripts"
            / self.variant_data.target_info.operating_system.name
            / self.variant_data.domain
            / "test_qt_preactions.sh",
            test_image_fs_extra_directory / "tests" / "VRTE_BT",
        )

        FsLocal.copy(
            cwd
            / "_bin"
            / "tests"
            / "VRTE_BT"
            / "log_sender",
            test_image_fs_extra_directory / "tests" / "VRTE_BT",
        )
        
        FsLocal.copy(
            cwd
            / "_bin"
            / "tests"
            / "VRTE_BT"
            / "overseer",
            test_image_fs_extra_directory / "tests" / "VRTE_BT",
        )

        if self.variant_data.domain == "VRTEonQNX":
            # Copy secpol
            FsLocal.copy(
                cwd
                / "_bt_tools"
                / "prp-os-addons"
                / "share"
                / "test"
                / "prp-os-addons"
                / "secpol",
                test_image_fs_extra_directory / "lib",
            )
        
        if self.variant_data.domain != "VRTEonQNX":
            FsLocal.copy(
                cwd / "tools" / "dhat" / "valgrind_3.15.0-r0_core2-64.ipk",
                test_image_fs_extra_directory,
            )


    def execute(self):
        """Setup method"""
        LOGGER.info('Setting up Exm binary test.')

        cwd = Path.cwd()

        # Create folder containing extra files that shall be stored on the target.
        test_image_fs_extra_directory: Path = self.paths.cwd.joinpath('_bt_fs_extra')
        FsLocal.create_directory(test_image_fs_extra_directory)

        #define final list of dependencies (common + target specific)
        additional_packages_tmp = conan_runtime_dependencies_common
        if self.variant_data.domain == "VRTEonQNX":
            LOGGER.info("Expanding conan_runtime_dependencies with QNX specific packages...")
            additional_packages_tmp = additional_packages_tmp + self.conan_runtime_dependencies_qnx_only
            # LOGGER.info("conan_runtime_dependencies:  ", *conan_runtime_dependencies)

        # Construct target test image object using pytatoo framework.
        target_image_builder: TargetImageBuilder = TargetImageBuilder(
            build_artifact_directory=self.paths.cwd.joinpath('_bt_image'),
            filesystem_extra_directory=test_image_fs_extra_directory,
            additional_packages=additional_packages_tmp,
            tool_base_directory=self.paths.cwd.joinpath('_bt_tools')
        )

        if self.arguments.get_argument('command') in ["all", "install"]:  # the args.command is "all"
            # install tooling
            LOGGER.info("install tooling")
            target_image_builder.install()

        if self.arguments.get_argument('command') in ["all", "image", "image+assembly"]:
            # Build the target test image. Everything which needs to
            # be on the qemu target image has to be copied to the
            # test_image_fs_extra_directory after that target_image_builder.create()
            # can be called.
            LOGGER.info("build target test image")
            self.assemble_test_image_fs_extra_directory(test_image_fs_extra_directory)
            target_image_builder.create()

        if self.arguments.get_argument('command') in ["all", "assembly", "image+assembly"]:
            # Assemble all artifacts needed for the test execution in VRTE_BT_dir folder.
            # The VRTE_BT_dir folder can be mounted in the VRTE_BT docker-image for
            # manual execution of tests.
            LOGGER.info("assemble test artifacts")

            # Copy BT test execution entry point script.
            FsLocal.copy(self.paths.binary_test_scripts_path.joinpath('bt_run.py'), self.paths.binary_test_executable_path)

            # extract the images produced by JSPL to VRTE_BT_dir
            target_image_builder.copy_target_image_files(self.paths.binary_test_executable_path)

            # Copy qemu_config.json for QEMU startup.
            FsLocal.copy(self.paths.binary_test_scripts_path.joinpath('qemu-config.json'), self.paths.binary_test_executable_path)

            # Copy pytest test file(s).
            FsLocal.copy(self.paths.binary_test_scripts_path.joinpath('test_EXM_BTs.py'), self.paths.binary_test_executable_path)
            FsLocal.copy(self.paths.binary_test_scripts_path.joinpath('tools.py'), self.paths.binary_test_executable_path)

        # target info not used here, added for demo purposes
        target_info = self.variant_data.target_info
        LOGGER.info(
            "os: %s v%s",
            target_info.operating_system.name,
            target_info.operating_system.version,
        )
        LOGGER.info("architecture: %s", target_info.architecture)


if __name__ == "__main__":
    ExmSetupBinaryTests().ara_dev_execute()

