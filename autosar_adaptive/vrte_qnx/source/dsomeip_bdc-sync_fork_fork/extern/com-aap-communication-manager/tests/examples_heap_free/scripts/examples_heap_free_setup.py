""" COM heap free examples setup """

#=====================================================================================
# C O P Y R I G H T
#-------------------------------------------------------------------------------------
# @copyright (c) 2024 ETAS GmbH & DENSO Corporation. All rights reserved.
#
# The reproduction, distribution and utilization of this file as
# well as the communication of its contents to others without express
# authorization is prohibited. Offenders will be held liable for the
# payment of damages. All rights reserved in the event of the grant
# of a patent, utility model or design.
#=====================================================================================

import logging
from pathlib import Path
import os
import sys
from enum import Enum

from pytatoo import SetupBinaryTest, TargetImageBuilder, FsLocal, TestTypes, Paths

sys.path.append(os.path.dirname(os.path.dirname(os.path.dirname(os.path.dirname(__file__)))))
from conanfile_base_com import ComCommunicationManagerBase  # NOQA

sys.path.append("tests/common/pytatoo")
import pytatoo_common  # NOQA

LOGGER: logging.Logger = logging.getLogger(__name__)


# List of all conan runtime dependencies needed on the target
CONAN_RUNTIME_DEPENDENCIES = ComCommunicationManagerBase.binarytest_runtime_dependencies

# Extend the default pytatoo classes to support this kind of "test"
class TestTypesExt(Enum):
    UNIT = 1
    COMPONENT = 2
    BINARY = 3
    EXAMPLES_HEAP_FREE = 4

class PathsExt(Paths):
    examples_heap_free_test_path: Path  #: Absolute path to the unit test base directory (defaults to <cwd>/tests/VRTE_UT).
    examples_heap_free_test_scripts_path: Path  #: Absolute path to the unit test scripts directory (defaults to <cwd>/tests/VRTE_UT/scripts).
    examples_heap_free_test_conanfile: Path  #: Absolute path to the unit test conanfile.py  (defaults to <cwd>/tests/VRTE_UT/conanfile.py).
    examples_heap_free_test_executable_path: Path  #: Absolute path to the unit test executable directory (defaults to <cwd>/_ut).
    examples_heap_free_test_report_path: Path  #: Absolute path to the unit test report directory (defaults to <cwd>/_test_reports/ut_reports).
    examples_heap_free_test_report_file_xml: Path  #: Absolute path to the unit test report file in XML format (defaults to <cwd>/_test_reports/ut_reports/ut_report.xml).
    examples_heap_free_test_report_file_html: Path  #: Absolute path to the unit test report file in HTML format (defaults to <cwd>/_test_reports/ut_reports/ut_report.html).
    examples_heap_free_test_logs_path: Path  #: Absolute path to the unit test logs directory (defaults to <cwd>/_test_reports/ut_logs).

    def __init__(self, cwd: Path = Path().cwd()):
        super().__init__()

        self.examples_heap_free_test_path = self.tests_path.joinpath('examples_heap_free')
        self.examples_heap_free_test_scripts_path = self.examples_heap_free_test_path.joinpath('scripts')
        self.examples_heap_free_test_conanfile = self.examples_heap_free_test_path.joinpath('conanfile.py')
        self.examples_heap_free_test_executable_path = self.cwd.joinpath('_examples_heap_free')
        self.examples_heap_free_test_report_path = self.report_path.joinpath('examples_heap_free_reports')
        self.examples_heap_free_test_report_file_xml = self.examples_heap_free_test_report_path.joinpath('examples_heap_free_report.xml')
        self.examples_heap_free_test_report_file_html = self.examples_heap_free_test_report_path.joinpath('examples_heap_free_report.html')
        self.examples_heap_free_test_logs_path = self.report_path.joinpath('examples_heap_free_logs')




class ComSetupHeapFreeExamples(SetupBinaryTest):
    """Setup COM Heap Free Examples"""
    def __init__(self):
        super().__init__()
        self._runtime_data.test_type = TestTypesExt.EXAMPLES_HEAP_FREE
        self._paths = PathsExt()


    def __assemble_test_image_fs_extra_directory(self, test_image_fs_extra_directory):
        """
        Copy all necessary artifacts to the 'test_image_fs_extra_directory'.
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

        # Create empty folders if not existent to avoid setup/download error in the pipeline when examples are not built.
        FsLocal.create_directory(self.paths.cwd / "_bin" / "share" / "tests" / "examples_heap_free", exist_ok=True)
        FsLocal.create_directory(self.paths.cwd / "_test_reports" / "_examples_heap_free_reports", exist_ok=True)

        FsLocal.copy(
            self.paths.cwd / "_bin" / "share" / "tests" / "examples_heap_free",
            test_image_fs_extra_directory / "share" / "tests",
        )

        pytatoo_common.copy_common_libs(test_image_fs_extra_directory / "lib")

    def execute(self):
        """Setup method."""

        # create folder containing extra files that shall be stored on the target
        test_image_fs_extra_directory: Path = self.paths.cwd.joinpath("_examples_heap_free_fs_extra")
        FsLocal.create_directory(test_image_fs_extra_directory)

        # construct target test image object
        target_image_builder: TargetImageBuilder = TargetImageBuilder(
            build_artifact_directory=self.paths.cwd.joinpath("_examples_heap_free_image"),
            filesystem_extra_directory=test_image_fs_extra_directory,
            additional_packages=CONAN_RUNTIME_DEPENDENCIES,
            tool_base_directory=self.paths.cwd.joinpath("_examples_heap_free_tools"),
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
                self.paths.examples_heap_free_test_executable_path
            )

            # QEMU config jsons for QEMU startup - FS1, FS2
            FsLocal.copy(
                self.paths.cwd / "tests" / "examples_heap_free" / "scripts",
                self.paths.examples_heap_free_test_executable_path.joinpath("qemu_cfg"),
                [
                    "qemu_config_FS1.json", "qemu_config_FS2.json"
                ],
            )

            # copy pytest fixtures
            FsLocal.copy(
                self.paths.cwd / "tests" / "conftest.py",
                self.paths.examples_heap_free_test_executable_path
            )

if __name__ == "__main__":
    ComSetupHeapFreeExamples().ara_dev_execute()
