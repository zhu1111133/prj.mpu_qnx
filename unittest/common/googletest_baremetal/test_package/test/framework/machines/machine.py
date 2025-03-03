# ============================================================================================================
# C O P Y R I G H T
# ------------------------------------------------------------------------------------------------------------
# copyright (C) 2022 Robert Bosch GmbH.
#
# The reproduction, distribution and utilization of this file as
# well as the communication of its contents to others without express
# authorization is prohibited. Offenders will be held liable for the
# payment of damages. All rights reserved in the event of the grant
# of a patent, utility model or design.
#
# Maintainer(s): EXTERNAL Vladislav Tsendrovskii (XC-DX/ESW4)
# ============================================================================================================

import abc
from typing import Tuple

ExecutionResult = Tuple[int, str]


class QualificationMachine(metaclass=abc.ABCMeta):
    @classmethod
    def __subclasshook__(cls, subclass):
        return (
            hasattr(subclass, "execute")
            and callable(subclass.execute)
            and hasattr(subclass, "download")
            and callable(subclass.download)
            or NotImplemented
        )

    @abc.abstractmethod
    def execute(self, args: list, env: dict) -> ExecutionResult:
        """
        Execute binary in qualification environment

        :param list args: list of arguments
        :param dict env: extra environment variables which should be added to environment
        :return: tuple (returncode : int, stdout : bytes, stderr : bytes)
        """
        raise NotImplementedError

    @abc.abstractmethod
    def download(self, src: str, dest: str) -> bool:
        """
        Download file from qualification environment to local dir

        :param str src: name of file which shoould be copyed
        :param str dest: where to place this file locally
        :return: True if success, False if failed
        """
        raise NotImplementedError
