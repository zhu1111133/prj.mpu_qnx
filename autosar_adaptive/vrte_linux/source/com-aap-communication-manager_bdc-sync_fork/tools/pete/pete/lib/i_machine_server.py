# **********************************************************************************************************************
# *                                                                                                                    *
# * COPYRIGHT RESERVED, Robert Bosch GmbH, 2022. All rights reserved.                                                  *
# * The reproduction, distribution and utilization of this document as well as the communication of its contents to    *
# * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.     *
# * All rights reserved in the event of the grant of a patent, utility model or design.                                *
# *                                                                                                                    *
# **********************************************************************************************************************

"""
Provision of an interface for machine servers.
"""


from typing import List

from .i_machine_client import IMachineClient


class IMachineServer:
    """
    Interface for a machine server instance.

    A machine server manages setup and teardown of the target machines
    and provides machine clients matching the machine configuration.
    """

    def initialize(self):
        """
        Initialize the machine server.

        Must be called before the server is used.
        """

    def get_machine_clients(self) -> List[IMachineClient]:
        """Return the machine clients, which match the server's configuration."""

    def start(self):
        """
        Start the machine server and prepare the machines.
        """

    def stop(self):
        """Stop the machines."""
