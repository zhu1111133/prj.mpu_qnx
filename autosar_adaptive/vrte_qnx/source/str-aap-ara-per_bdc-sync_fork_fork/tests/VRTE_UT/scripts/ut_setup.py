""" The unit test setup script.

    Precondition: Primary packages are built with Conan.
"""
# ********************************************************************************************************************
# *                                                                                                                  *
# * COPYRIGHT RESERVED, Robert Bosch GmbH, 2023. All rights reserved.                                                *
# * The reproduction, distribution and utilization of this document as well as the communication of its contents to  *
# * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.   *
# * All rights reserved in the event of the grant of a patent, utility model or design.                              *
# *                                                                                                                  *
# ********************************************************************************************************************

import logging
import sys
from pathlib import Path
from typing import List

from pytatoo import FsLocal, SetupUnitTest, TargetImageBuilder

sys.path.append("./")
from conan_dependencies import ARA_PER_CONAN_DEPENDENCIES

LOGGER: logging.Logger = logging.getLogger(__name__)


# list all conan runtime dependencies needed on the target (all of them for now)
ut_runtime_dependencies: List[str] = [
    d.reference()
    for d in ARA_PER_CONAN_DEPENDENCIES
    if (d.is_runtime and d.is_direct) or d.is_test_runtime
]


class PerLibSetupUnitTests(SetupUnitTest):
    """Setup unit tests implementation."""

    def __assemble_test_image_fs_extra_directory(self, test_image_fs_extra_directory):
        """Assemble the extra files/folders to add to the image."""

        path = self.paths.cwd
        # create folder containing extra files that shall be stored on the target
        lib_dir: Path = test_image_fs_extra_directory.joinpath("lib")
        ut_dir: Path = path.joinpath("_bin", "share", "test", "VRTE_UT")
        ctc_lib: Path = ut_dir.joinpath("lib", "libctchota.so")

        FsLocal.create_directory(test_image_fs_extra_directory)

        # libctchota
        if ctc_lib.is_file():
            FsLocal.copy(ctc_lib, lib_dir)

        # copy UTs
        FsLocal.copy(ut_dir, test_image_fs_extra_directory)

        # Copy list of uts to run.
        FsLocal.copy(path.joinpath("tests", "VRTE_UT", "test-list.yaml"),
                     self.paths.unit_test_executable_path)


    def execute(self):
        """Setup method."""
        LOGGER.info("Setting up STR unit tests.")

        # Create folder containing extra files that shall be stored on the target.
        test_image_fs_extra_directory: Path = self.paths.cwd.joinpath("_ut_fs_extra")
        FsLocal.create_directory(test_image_fs_extra_directory)

        # Construct target test image object using pytatoo framework.
        target_image_builder: TargetImageBuilder = TargetImageBuilder(
            build_artifact_directory=self.paths.cwd.joinpath("_ut_image"),
            filesystem_extra_directory=test_image_fs_extra_directory,
            additional_packages=ut_runtime_dependencies,
            tool_base_directory=self.paths.cwd.joinpath("_ut_tools"),
        )

        if self.arguments.get_argument("command") in ["all", "install"]:
            # Use pytatoo to install tooling, i.e. run conan install command.
            LOGGER.info("Install tooling.")
            target_image_builder.install()

        if self.arguments.get_argument("command") in ["all", "image", "image+assembly"]:
            # Build the target test image. Everything which needs to
            # be on the qemu target image has to be copied to the
            # test_image_fs_extra_directory after that target_test_image.create()
            # can be called.
            LOGGER.info("Build target test image.")
            self.__assemble_test_image_fs_extra_directory(test_image_fs_extra_directory)
            target_image_builder.create()

        if self.arguments.get_argument("command") in [
            "all",
            "assembly",
            "image+assembly",
        ]:
            # Assemble all artifacts needed for the test execution in
            # Paths().unit_test_executable_path folder.
            LOGGER.info("Assemble test artifacts.")

            # Copy UT test execution entry point script.
            FsLocal.copy(
                self.paths.unit_test_scripts_path.joinpath("ut_run.py"),
                self.paths.unit_test_executable_path,
            )

            # Extract the images produced by JSPL to Paths().unit_test_executable_path.
            target_image_builder.copy_target_image_files(
                self.paths.unit_test_executable_path
            )

            # Copy qemu_config.json for QEMU startup.
            FsLocal.copy(
                self.paths.unit_test_scripts_path.joinpath("qemu-config.json"),
                self.paths.unit_test_executable_path,
            )

        # Target info not used here, added for demo purposes.
        target_info = self.variant_data.target_info
        LOGGER.info(
            "OS: %s v%s",
            target_info.operating_system.name,
            target_info.operating_system.version,
        )
        LOGGER.info("Architecture: %s", target_info.architecture)


if __name__ == "__main__":
    PerLibSetupUnitTests().ara_dev_execute()
