""" Binary test setup """

# precondition: primary packages are build with conan
# ********************************************************************************************************************
# *                                                                                                                  *
# * COPYRIGHT RESERVED, Robert Bosch GmbH, 2022. All rights reserved.                                                *
# * The reproduction, distribution and utilization of this document as well as the communication of its contents to  *
# * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.   *
# * All rights reserved in the event of the grant of a patent, utility model or design.                              *
# *                                                                                                                  *
# ********************************************************************************************************************

import logging
from pathlib import Path
import os
import shutil
import subprocess
import sys

from pytatoo import SetupBinaryTest, TargetImageBuilder, FsLocal

sys.path.append(
    os.path.dirname(os.path.dirname(os.path.dirname(os.path.dirname(__file__))))
)
from conanfile_base_com import ComCommunicationManagerBase  # NOQA

sys.path.append("tests/common/pytatoo")
import pytatoo_common  # NOQA

LOGGER: logging.Logger = logging.getLogger(__name__)


# List of all conan runtime dependencies needed on the target
CONAN_RUNTIME_DEPENDENCIES = ComCommunicationManagerBase.binarytest_runtime_dependencies


class ComSetupBinaryTests(SetupBinaryTest):
    """Setup COM Binary Tests"""

    def __install_scapy_image(self):
        """Install the scapy Yocto image for tests using scapy"""

        FsLocal.create_directory("scapy-img/dl", exist_ok=True)
        FsLocal.create_directory("scapy-img/qemu", exist_ok=True)

        cmd = """conan install yocto-image-dev/3.5.0-202207b1@vrte-ci/tools 
        -s os=Linux 
        -s arch=x86_64 
        -s os.distro=Yocto 
        -s os.distro.version=3.1.9 
        -o target=qemu 
        --generator=deploy 
        -if scapy-img/dl"""

        LOGGER.info(f"Performing: {cmd}")
        completedProcess = subprocess.run(cmd.split())
        try:
            completedProcess.check_returncode()
        except subprocess.CalledProcessError:
            raise Exception("Conan install for the scapy Yocto image failed!")

        dlArtifactsDir = f"scapy-img/dl/yocto-image-dev"
        dlRootFs = f"{dlArtifactsDir}/core-image-rta-vrte-dev-qemux86-64.ext4"
        dlKernel = f"{dlArtifactsDir}/bzImage"
        qemuRootFs = "scapy-img/qemu/yocto-poky-rfs-scapy.qcow2"
        qemuKernel = "scapy-img/qemu/bzImage-scapy"

        cmd = f"qemu-img convert -O qcow2 {dlRootFs} {qemuRootFs}"

        LOGGER.info(f"Performing: {cmd}")
        completedProcess = subprocess.run(cmd.split())
        try:
            completedProcess.check_returncode()
        except subprocess.CalledProcessError:
            raise Exception(
                'Failed to execute "qemu-img convert" ... do you have qemu installed?'
            )

        shutil.copy(f"{dlKernel}", f"{qemuKernel}")

    def __assemble_test_image_fs_extra_directory(self, test_image_fs_extra_directory):
        """
        Copy all necessary test artifacts to the 'test_image_fs_extra_directory'.
        This includes but is not limited to scripts, binaries, libraries, keystores and so forth.
        """

        FsLocal.copy(
            self.paths.cwd
            / "tests"
            / "common"
            / "pytatoo"
            / "scripts"
            / self.variant_data.domain,
            test_image_fs_extra_directory / "etc",
            ["startup_test.sh", "shell_settings.sh"],
        )

        FsLocal.copy(
            self.paths.cwd / "_bin" / "rb-com" / "bin",
            test_image_fs_extra_directory,
        )

        FsLocal.copy(
            self.paths.cwd / "_bin" / "share" / "tests" / "VRTE_BT",
            test_image_fs_extra_directory / "share" / "tests",
        )

        FsLocal.copy(
            self.paths.cwd / "_bin" / "share" / "tests" / "lib",
            test_image_fs_extra_directory / "lib",
            ["libsomeip_mock_server.so"],
        )

        pytatoo_common.copy_common_libs(test_image_fs_extra_directory / "lib")

    def execute(self):
        """Setup method."""

        self.__install_scapy_image()

        # create folder containing extra files that shall be stored on the target
        test_image_fs_extra_directory: Path = self.paths.cwd.joinpath("_bt_fs_extra")
        FsLocal.create_directory(test_image_fs_extra_directory)

        # construct target test image object
        target_image_builder: TargetImageBuilder = TargetImageBuilder(
            build_artifact_directory=self.paths.cwd.joinpath("_bt_image"),
            filesystem_extra_directory=test_image_fs_extra_directory,
            additional_packages=CONAN_RUNTIME_DEPENDENCIES,
            tool_base_directory=self.paths.cwd.joinpath("_bt_tools"),
        )

        if self.arguments.get_argument("command") in ["all", "install"]:
            # Use pytatoo to install tooling, i.e. run conan install command.
            LOGGER.info("Install tooling")
            target_image_builder.install()

        if self.arguments.get_argument("command") in ["all", "image", "image+assembly"]:
            # Build the target test image. Everything which needs to
            # be on the qemu target image has to be copied to the
            # test_image_fs_extra_directory after that target_image_builder.create()
            # can be called.
            LOGGER.info("Build target test image")
            self.__assemble_test_image_fs_extra_directory(test_image_fs_extra_directory)
            target_image_builder.create()

        if self.arguments.get_argument("command") in [
            "all",
            "assembly",
            "image+assembly",
        ]:
            # Assemble all artifacts needed for the test execution in test_dir folder.
            # The test_dir folder can be mounted in the bt docker-image for
            # manual execution of tests.
            LOGGER.info("Assemble test artifacts")

            # extract the images produced by JSPL to test_dir
            target_image_builder.copy_target_image_files(
                self.paths.binary_test_executable_path
            )

            # QEMU config jsons for QEMU startup - FS1, FS2, FS3, FS1_scapy, FS2_scapy, FS3_scapy
            FsLocal.copy(
                self.paths.cwd / "tests" / "VRTE_BT" / "scripts",
                self.paths.binary_test_executable_path.joinpath("qemu_cfg"),
                [
                    "qemu_config_FS1.json",
                    "qemu_config_FS2.json",
                    "qemu_config_FS3.json",
                    "qemu_config_scapy_fs1.json",
                    "qemu_config_scapy_fs2.json",
                    "qemu_config_scapy_fs3.json",
                ],
            )

            # copy pytest fixtures
            FsLocal.copy(
                self.paths.cwd / "tests" / "conftest.py",
                self.paths.binary_test_executable_path,
            )

            # pytest test files
            FsLocal.copy(
                self.paths.cwd / "tests" / "VRTE_BT" / "pytatoo",
                self.paths.binary_test_executable_path,
            )


if __name__ == "__main__":
    ComSetupBinaryTests().ara_dev_execute()
