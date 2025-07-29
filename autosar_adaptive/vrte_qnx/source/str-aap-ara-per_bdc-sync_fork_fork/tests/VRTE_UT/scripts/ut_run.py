""" Example showing how to run unit tests using the pytatoo framework.

    The unit tests are located and executed in the "_ut" folder.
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
import shutil
from pathlib import Path

from pytatoo import (
    ConnectionDetails,
    ConnectionDetailsFactory,
    FsLocal,
    QemuCtrl,
    RunUnitTest,
    RemoteTestExecutor,
    RemoteTestExecutorFactory,
)

LOGGER: logging.Logger = logging.getLogger(__name__)


class FcBlueprintRunUnitTests(RunUnitTest):
    """Execute unit tests implementation."""

    def custom_arguments(self):
        """Custom argument handler."""
        self.arguments.add_argument(
            "w",
            "wait",
            help="Wait for key press before terminating QEMU.",
            action="store_true",
        )
        self.arguments.add_argument(
            "d",
            "dry-run",
            help="Start the image but don't run any tests",
            action="store_true",
        )

    def execute(self):
        """Run method."""
        LOGGER.info("Running STR unit tests.")

        # Target info is not used here, just added for demo purposes.
        target_info = self.variant_data.target_info
        LOGGER.info(
            "OS: %s v%s",
            target_info.operating_system.name,
            target_info.operating_system.version,
        )
        LOGGER.info("Architecture: %s", target_info.architecture)

        # Create log and report files directories from scratch using the
        # pytatoo framework.
        FsLocal.create_directory(self.paths.unit_test_logs_path)
        FsLocal.create_directory(self.paths.unit_test_report_path)

        # Copy over the qcow2 image so that the original qcow2 stays unchanged.
        LOGGER.info("Copy qcow2 image.")
        shutil.copy(
            self.paths.cwd.joinpath("qemu-disk.qcow2"),
            self.paths.cwd.joinpath("qemu-disk-ut-tmp.qcow2"),
        )

        # Define connection details using the pytatoo framework.
        connection_details: ConnectionDetails = (
            ConnectionDetailsFactory()
            .with_name("qemu")
            .with_hostname("127.0.0.1")
            .with_port(2210)
            .with_credentials_from_variants()
            .build()
        )

        # Start a QEMU target using the pytatoo framework.
        LOGGER.info("Starting Qemu instance.")
        qemu: QemuCtrl = QemuCtrl("qemu-config.json")
        qemu.start()

        if self.arguments.get_argument("dry_run"):
            LOGGER.info("QEMU Image started")
        else:
            rte: RemoteTestExecutor = (
                RemoteTestExecutorFactory()
                .with_test_definition_path(Path("test-list.yaml"))
                .with_connection(connection_details)
                .build()
            )

            rte.shuffle_tests_to_buckets()
            try:
                rte.run_tests()
            except RuntimeError:
                LOGGER.info("Some tests failed")

        if self.arguments.get_argument("wait") or self.arguments.get_argument(
            "dry_run"
        ):
            input("Press Enter to terminate QEMU ...")


if __name__ == "__main__":
    FcBlueprintRunUnitTests().ara_dev_execute()
