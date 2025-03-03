# ============================================================================
#  C O P Y R I G H T
# -----------------------------------------------------------------------------
#  Copyright (c) 2023 by Robert Bosch GmbH. All rights reserved.
#
#  This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
#  distribution is an offensive act against international law and may be
#  prosecuted under federal law. Its content is company confidential.
# =============================================================================
#  Filename: clwarnings.py
# ----------------------------------------------------------------------------
"""Defines CLWarnings class"""

import typing
from collections import Counter
from os import path as os_path

from swq.common.logger import LOGGER
from swq.compiler.diff_reports.clwarning import CLWarning
from swq.compiler.diff_reports.git_utils import get_file_content_from_ref
from swq.compiler.diff_reports.lhdiff import LHDiff
from swq.compiler.diff_reports.diff_reports_utils import read_file, strip_drive


class CLWarnings(Counter):
    """Object containing list of warnings
    """
    def __init__(self, warnings: dict = None):
        super().__init__()
        if warnings:
            for warning in warnings:
                super().update({CLWarning(warning): warning['quantity']})

    def __sub__(self, other):
        result = CLWarnings()
        diff = super().__sub__(other)
        for elem, count in diff.items():
            result.update({elem: count})
        return result

    @classmethod
    def fromkeys(cls, iterable, v=None):
        raise NotImplementedError(
            'Counter.fromkeys() is undefined. Use Counter(iterable) instead.')

    def filter_by_domain(self, domain: str) -> 'CLWarnings':
        """ Filter warnings that belong to specified domain
        """
        LOGGER.debug(f'Filtering by domain: "{domain}"...')
        result = CLWarnings()
        for elem, count in self.items():
            if elem.domain == domain:
                result.update({elem: count})
        return result

    def filter_by_types(self, types: list) -> 'CLWarnings':
        """ Filter out specific warning types

        Args:
          types: list of type strings to filter out
        """
        LOGGER.debug(f'Filtering out types: "{types}"...')
        result = CLWarnings()
        types_upper = [t.upper() for t in types]
        for elem, count in self.items():
            if (elem.type_name is None) or (elem.type_name.upper()
                                            not in types_upper):
                result.update({elem: count})
        return result

    def filter_by_component(self, component: str) -> 'CLWarnings':
        """Filter out warnings with specified component
        """
        result = CLWarnings()
        for elem, count in self.items():
            if component.upper() not in map(lambda team: team.upper(),
                                            elem.teams):
                result.update({elem: count})
        return result

    def get_warnings_per_component(self) -> typing.Counter:
        """ Get warning count per component
            If warning belongs to multiple components,
            adds warnings quantity to each component
        """
        result: typing.Counter = Counter()
        for elem, count in self.items():
            for team in elem.teams:
                result.update({team: count})
        return result

    def filter_with_changed_files(self, changed_files: list) -> 'CLWarnings':
        """Filter warnings Counter by removing counter items
           that do not contain paths from changed files list

        Args:
          changed_files: list of changed files in form of
          'dir/subdir/subdir2/filename'
        """
        result = CLWarnings()
        LOGGER.debug('Changed files are: %s', changed_files)
        LOGGER.debug('Filtering with changed files...')

        for warning, count in self.items():
            file = os_path.normpath(warning.file_path)
            path = strip_drive(file)
            if any(
                    map(lambda changed_file, path=path: changed_file.endswith(
                        path),
                        changed_files)):
                LOGGER.debug('Path %s is found in changed files file', path)
                result.update({warning: count})
        return result

    def find_code_shift(self, commit_hash: str, project_root) -> 'CLWarnings':
        """ Track changed line numbers in code and apply
            these changes to warnings"""
        result = CLWarnings()
        for warning, count in self.items():
            normalized_warning_file_path = \
                os_path.relpath(os_path.normpath(warning.file_path))
            LOGGER.debug('%s, %s, %s', normalized_warning_file_path,
                         warning.row, commit_hash)
            old_file_content = get_file_content_from_ref(
                commit_hash,
                strip_drive(normalized_warning_file_path).replace('\\', '/'))
            new_file_content = read_file(
                strip_drive(normalized_warning_file_path).replace('\\', '/'))
            lhdiff = LHDiff(old_lines=old_file_content.split('\n'),
                            new_lines=new_file_content.split('\n'))
            for src_line, dst_line in lhdiff.unchanged_line_nums:
                if warning.row == src_line:
                    warning.row = dst_line
                    break
            result.update({warning: count})
        return result

    def apply_renames(
            self, renames: typing.List[typing.Tuple[str,
                                                    str]]) -> 'CLWarnings':
        result = CLWarnings()
        if renames:
            renames = [(src.replace('/', '\\'), dst.replace('/', '\\'))
                       for src, dst in renames]
            for warning, count in self.items():
                for source, destination in renames:
                    if warning.file_path.endswith(source):
                        warning.file_path = destination
                result.update({warning: count})
        return result if len(result) > 0 else self
