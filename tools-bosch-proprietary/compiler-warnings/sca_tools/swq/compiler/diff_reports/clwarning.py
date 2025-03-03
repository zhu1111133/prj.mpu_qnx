# ============================================================================
#  C O P Y R I G H T
# -----------------------------------------------------------------------------
#  Copyright (c) 2023 by Robert Bosch GmbH. All rights reserved.
#
#  This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
#  distribution is an offensive act against international law and may be
#  prosecuted under federal law. Its content is company confidential.
# =============================================================================
#  Filename: clwarning.py
# ----------------------------------------------------------------------------
"""Defines CLWarning class"""

from os import path as os_path


class CLWarning:
    """Compiler/Linker warning object
    """
    def __init__(self, warning_data: dict):
        self.file_path = os_path.normpath(warning_data['file_path'])
        self.row = warning_data['row']
        self.column = warning_data['column']
        self.message = warning_data['message']
        self.components = warning_data['components']
        self.teams = warning_data['teams']
        self.severity = warning_data['severity']
        self.type_name = warning_data['type_name']
        self.quantity = None
        self.domain = warning_data['domain']
        self.pr_related = True

    def __eq__(self, other: 'CLWarning') -> bool:
        select_keys = [
            'file_path', 'message', 'components', 'severity', 'type_name',
            'row'
        ]
        return self.__class__ == other.__class__ and \
               ({k: v for k, v in self.__dict__.items() if k in select_keys} ==
                {k: v for k, v in other.__dict__.items() if k in select_keys})

    def __repr__(self) -> str:
        return f'{self.__class__.__name__}({self.__dict__})'

    def __hash__(self) -> int:
        severity = self.severity or ''
        type_name = self.type_name or ''
        message = self.message or ''

        return hash(self.file_path + message + repr(self.components) +
                    severity + type_name + str(self.row))
