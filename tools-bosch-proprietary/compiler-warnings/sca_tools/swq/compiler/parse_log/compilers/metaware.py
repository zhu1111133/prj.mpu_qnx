# -----------------------------------------------------------------------------
#  Copyright (c) 2023 by Robert Bosch GmbH. All rights reserved.
#
#  This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
#  distribution is an offensive act against international law and may be
#  prosecuted under federal law. Its content is company confidential.
# =============================================================================
#  Filename: metaware.py
# ----------------------------------------------------------------------------
""" Metaware Compiler Class """
import pathlib
from swq.compiler.parse_log.compilers import base
from swq.compiler.parse_log import compiler_warning


class Compiler(base.CompilerBase):
    """ Compiler implementation for Metaware compiler"""
    def __init__(self):
        name = "metaware"
        warnings_regex = r'(\S*):(\d+):(\d+): warning:\s?(.+)'
        regex_unknown_warnings = \
            r'(.+) (?!\(Warning\) In file)\(Warning\) (.+)'
        linker_warning_regex = \
            r'.*(\(Warning\) In file) (\S+):(\n\|)(.+)'

        super().__init__(name, warnings_regex, regex_unknown_warnings, True,
                         None, linker_warning_regex)

    def get_warnings_from_lines(self, lines, filemapping):
        """
        Extracts warnings from log lines and returns list of CompilerWarnings
        and linkerWarnings
        """

        warnings = []
        for line in lines:
            matches = self.compiled_regex.findall(line)
            for match in matches:
                match = tuple(filter(None, match))
                message = match[3].strip().replace(';', '').replace(
                    '\r', '').replace('\n', '')
                warnings.append(
                    compiler_warning.CompilerWarning(match[0], int(match[1]),
                                                     int(match[2]), message,
                                                     None, 'compiler'))

            matches = self.compiled_regex_unknown_warning.findall(line)
            for match in matches:
                message = match[1].strip().replace(';', '').replace(
                    '\r', '').replace('\n', '')
                warnings.append(
                    compiler_warning.CompilerWarning('UnKnownWarnings', 'NA',
                                                     None, message, None,
                                                     'compiler'))

            matches = self.compiled_regex_linker_warning.findall(line)
            for match in matches:
                filename = match[1]
                filepath = filemapping.get(
                    pathlib.Path(filename).stem) or filename
                message = match[3].strip().replace(';', '').replace(
                    '\r', '').replace('\n', '')
                warnings.append(
                    compiler_warning.CompilerWarning(filepath, 'NA', None,
                                                     message, None, 'linker'))

        return warnings
