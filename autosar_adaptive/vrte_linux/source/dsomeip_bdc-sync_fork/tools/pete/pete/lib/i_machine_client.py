# **********************************************************************************************************************
# *                                                                                                                    *
# * COPYRIGHT RESERVED, Robert Bosch GmbH, 2022. All rights reserved.                                                  *
# * The reproduction, distribution and utilization of this document as well as the communication of its contents to    *
# * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.     *
# * All rights reserved in the event of the grant of a patent, utility model or design.                                *
# *                                                                                                                    *
# **********************************************************************************************************************

"""
Interface for machine clients.
"""

from concurrent.futures import ThreadPoolExecutor
from .i_file_interface import IFileInterface


class IMachineClient:
    def connect(self):
        """Connect to the machine."""

    def close(self):
        """Close the connection to the machine (=disconnect)."""

    def get_file_interface(self) -> IFileInterface:
        """Get access to the file interface used to upload & download files to the machine."""

    def execute(self, cmd, console_prefix=None,
                stdout_callback=None, check_abort_callback=None) -> int:
        """Execute a command on the machine."""

    def run_app(self, app):
        """Run a given app on this machine."""

    def start_app(self, app, thread_executor: ThreadPoolExecutor):
        """Start a given app on this machine."""
