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

import logging
from pathlib import Path
import os
import sys
from os import environ

from pytatoo import SetupComponentTest, TargetImageBuilder, FsLocal

sys.path.append(
    os.path.dirname(os.path.dirname(os.path.dirname(os.path.dirname(__file__))))
)
from conanfile_base_com import ComCommunicationManagerBase  # NOQA

sys.path.append("tests/common/pytatoo")
import pytatoo_common  # NOQA

LOGGER: logging.Logger = logging.getLogger(__name__)


# List of all conan runtime dependencies needed on the target.
CONAN_RUNTIME_DEPENDENCIES = ComCommunicationManagerBase.comptest_runtime_dependencies


class ComSetupComponentTests(SetupComponentTest):
    """Setup COM Component Tests"""

    def __assemble_test_image_fs_extra_directory(self, test_image_fs_extra_directory):
        """
        Copy all necessary test artifacts to the 'test_image_fs_extra_directory'.
        This includes but is not limited to scripts, binaries, libraries and so forth.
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
            self.paths.cwd / "_bin" / "rb-com" / "bin", test_image_fs_extra_directory
        )

        FsLocal.copy(
            self.paths.cwd / "_bin" / "share" / "tests" / "VRTE_CT",
            test_image_fs_extra_directory / "share" / "tests",
        )

        # This section of code is intended to add sanitizer libraries to the test image when creating the VRTEonLinux test image.
        # These sanitizer libraries are used for runtime analysis and can help detect various types of bugs and vulnerabilities
        # in the code.

        # if self.variant_data.domain == "VRTEonLinux":
        #     try:
        #         SDKTARGETSYSROOT = environ.get("SDKTARGETSYSROOT")

        #         lib_asan5 = Path(SDKTARGETSYSROOT).joinpath("usr").joinpath("lib").joinpath("libasan.so.5.0.0")
        #         lib_ubsan1 = Path(SDKTARGETSYSROOT).joinpath("usr").joinpath("lib").joinpath("libubsan.so.1.0.0")
        #         lib_lsan0 = Path(SDKTARGETSYSROOT).joinpath("usr").joinpath("lib").joinpath("liblsan.so.0.0.0")
        #         lib_tsan0 = Path(SDKTARGETSYSROOT).joinpath("usr").joinpath("lib").joinpath("libtsan.so.0.0.0")

        #         libs = [lib_asan5, lib_ubsan1, lib_lsan0, lib_tsan0]

        #         for lib in libs:
        #             if lib.exists():
        #                 FsLocal.copy(lib, test_image_fs_extra_directory / "lib")
        #                 lib_name = lib.name.split(".")[0]
        #                 os.system("ln -s {lib_path} {lib_dir}/{lib_name}".format(lib_path=lib, lib_dir=test_image_fs_extra_directory / "lib", lib_name=lib_name))
        #     except Exception:
        #         sys.exit(traceback.format_exc())

        pytatoo_common.copy_common_libs(test_image_fs_extra_directory / "lib")

    def execute(self):
        """Setup method."""

        # create folder containing extra files that shall be stored on the target
        test_image_fs_extra_directory: Path = self.paths.cwd.joinpath("_ct_fs_extra")
        FsLocal.create_directory(test_image_fs_extra_directory)

        # construct target test image object
        target_image_builder: TargetImageBuilder = TargetImageBuilder(
            build_artifact_directory=self.paths.cwd.joinpath("_ct_image"),
            filesystem_extra_directory=test_image_fs_extra_directory,
            additional_packages=CONAN_RUNTIME_DEPENDENCIES,
            tool_base_directory=self.paths.cwd.joinpath("_ct_tools"),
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
                self.paths.component_test_executable_path
            )

            # qemu_config.json for QEMU startup - FS1 only
            FsLocal.copy(
                self.paths.cwd / "tests" / "VRTE_CT" / "scripts",
                self.paths.component_test_executable_path.joinpath("qemu_cfg"),
                ["qemu_config_FS1.json"],
            )

            # copy pytest fixtures
            FsLocal.copy(
                self.paths.cwd / "tests" / "conftest.py",
                self.paths.component_test_executable_path,
            )


if __name__ == "__main__":
    ComSetupComponentTests().ara_dev_execute()
