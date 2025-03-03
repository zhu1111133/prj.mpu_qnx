# ============================================================================
#  C O P Y R I G H T
# -----------------------------------------------------------------------------
#  Copyright (c) 2023 by Robert Bosch GmbH. All rights reserved.
#
#  This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
#  distribution is an offensive act against international law and may be
#  prosecuted under federal law. Its content is company confidential.
# =============================================================================
#  Filename: lhdiff.py
# ----------------------------------------------------------------------------
"""Module contains diff operation related classes"""

from enum import Enum
from typing import List, Tuple, Optional
import difflib


class DiffOperation(Enum):
    """ Diff Operations that correspond to line prefixes in difflib
    """
    REMOVED = '- '
    ADDED = '+ '
    INFO = '? '
    UNCHANGED = '  '


class LHDiffParams:    # pylint: disable=E1136
    def __init__(self,
                 context_lines: Optional[int] = None,
                 context_sim_weight: Optional[float] = None,
                 content_sim_weight: Optional[float] = None):
        self.context_lines: int = context_lines or 4
        self.context_sim_weight: float = context_sim_weight or 0.4
        self.content_sim_weight: float = content_sim_weight or 0.6


class LHDiff:
    def __init__(self,
                 old_lines: List[str],
                 new_lines: List[str],
                 params: LHDiffParams = LHDiffParams()):
        self.old_lines = old_lines
        self.new_lines = new_lines
        self.params = params
        self.removed_line_nums, \
            self.added_line_nums, \
            self.unchanged_line_nums = self._calculate_line_nums()

    def _get_line_nums_for_op(
            self, operation: DiffOperation) -> Tuple[List[int], List[int]]:
        """ Returns list of line numbers (not array indicies) that correspond
            to the specified operation.

        :param operation: diff operation (e.g. DiffOperation.ADD)
        :return: List of line numbers for specified operation
        """

        diffs = difflib.Differ().compare(self.old_lines, self.new_lines)
        line_number: int = 0
        changed_lines_nums: List[int] = []
        unchanged_lines_nums: List[int] = []
        for line in diffs:
            operation_code: str = line[:2]
            if operation_code == DiffOperation.UNCHANGED.value:
                line_number += 1
                unchanged_lines_nums.append(line_number)
            elif operation_code == operation.value:
                line_number += 1
                changed_lines_nums.append(line_number)
        return changed_lines_nums, unchanged_lines_nums

    def _calculate_line_nums(
            self) -> Tuple[List[int], List[int], List[Tuple[int, int]]]:
        """ Returns list of line numbers (not array indicies) that correspond
            to the specified operation.

        :return: List of tuples
        """
        removed_line_nums, old_line_nums = self._get_line_nums_for_op(
            DiffOperation.REMOVED)
        added_line_nums, new_line_nums = self._get_line_nums_for_op(
            DiffOperation.ADDED)

        return removed_line_nums, added_line_nums, list(
            zip(old_line_nums, new_line_nums))
