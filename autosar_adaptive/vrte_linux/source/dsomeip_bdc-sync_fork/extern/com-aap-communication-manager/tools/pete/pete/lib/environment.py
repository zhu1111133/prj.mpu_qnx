# **********************************************************************************************************************
# *                                                                                                                    *
# * COPYRIGHT RESERVED, Robert Bosch GmbH, 2021. All rights reserved.                                                  *
# * The reproduction, distribution and utilization of this document as well as the communication of its contents to    *
# * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.     *
# * All rights reserved in the event of the grant of a patent, utility model or design.                                *
# *                                                                                                                    *
# **********************************************************************************************************************

"""
Provision of an Environment class, which contains pete's main building blocks.
"""

from typing import List, Type
from .i_machine_server import IMachineServer
from .token_replacer import TokenReplacer
from .i_interceptor import IInterceptor


class Environment():
    def __init__(self):
        # Tokens, which will be replaced before parsing the json files
        # Additionally the following tokens are always available (via pete main):
        # - {remoteTestDir} : Path to the test's main dir on the target
        # TODO: Which other "default" variables do we want to support?
        self.token_replacer = TokenReplacer()
        # The list of supported machine servers
        # Format is a dictionary, 'key' referring to the type and 'value' to the implementation
        self.machine_servers: dict[str, IMachineServer] = {}
        # The list of supported test runners
        # Format is a dictionary, 'key' referring to the type and 'value' to the implementation
        self.test_runners: dict[str] = {}
        # The list of installed interceptors
        self.interceptors: List[IInterceptor] = []

    def add_machine_server(self, type_str: str, impl_cls: Type[IMachineServer]):
        """Add a machine server to the environment."""
        if type_str in self.machine_servers:
            raise ValueError(f"{type_str} is already present.")
        self.machine_servers[type_str] = impl_cls

    def get_machine_server(self, type_str: str) -> Type[IMachineServer]:
        """Get a machine server from a type string."""
        try:
            machine_server = self.machine_servers[type_str]
        except KeyError as exc:
            raise ValueError(
                f"Configured machine server \"{type_str}\" but only {self.machine_servers} is known.") from exc
        return machine_server

    def add_test_runner(self, type_str: str, impl_cls: Type):
        """Add a test runner to the environment."""
        if type_str in self.test_runners:
            raise ValueError(f"{type_str} is already present.")
        self.test_runners[type_str] = impl_cls

    def get_test_runner(self, type_str: str):
        """
        Get a test runner from a type string.
        """
        try:
            test_runner = self.test_runners[type_str]
        except KeyError as exc:
            if not type_str:
                raise ValueError("No default test runner specified.") from exc
            raise ValueError(
                f"Configured test runner \"{type_str}\", but only {self.test_runners.keys()} is known.") from exc
        return test_runner
