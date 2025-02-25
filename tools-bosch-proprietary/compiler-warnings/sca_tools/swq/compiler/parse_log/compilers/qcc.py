# -----------------------------------------------------------------------------
#  Copyright (c) 2023 by Robert Bosch GmbH. All rights reserved.
#
#  This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
#  distribution is an offensive act against international law and may be
#  prosecuted under federal law. Its content is company confidential.
# =============================================================================
#  Filename: qcc.py
# ----------------------------------------------------------------------------
""" QCC Compiler Class """
from swq.compiler.parse_log.compilers import base
from swq.compiler.parse_log import compiler_warning

from swq.common.logger import LOGGER


class Compiler(base.CompilerBase):
    """ Compiler implementation for qcc compiler"""
    def __init__(self):
        name = "qcc"

        # QCC and GCC long warning diagnostics format
        line_regex_long_gcc = r'((\S*):(\d+):(\d+)|(\S*):(\d+)):'
        warning_regex_long_gcc = r'warning:\s(.+[\r\n].+[\r\n]*)'
        warnings_long_gcc = f"{line_regex_long_gcc} {warning_regex_long_gcc}"

        regex = warnings_long_gcc

        regex_unknown_warnings = \
            r'\s*At end of source: warning: ([^\n]*)'
        wregex = r"\[-W(.*)\]"
        linker_warnings_regex = r'(\S*ld):\swarning:\s(.*)'
        super().__init__(name, regex, regex_unknown_warnings, True, wregex,
                         linker_warnings_regex)

    def get_warning_name(self, line):
        """
        Extracts warning name from the compiler warnings message or sets it
        to None, if it is impossible
        """
        warning_name_match = self.warning_id_regex.search(line)
        warning_name = None
        if warning_name_match:
            warning_name = warning_name_match.group(1)
            LOGGER.debug("Extracted warning name '%s' from message '%s'",
                         warning_name, line.strip())
        else:
            LOGGER.warning("Did not find warning name match for warning '%s'",
                           line)
        return warning_name

    def get_warnings_from_lines(self, lines, _):
        """
        Extracts warnings from log lines and returns list of CompilerWarnings
        and linkerWarnings
        """

        warnings = []
        for line in lines:
            matches = self.compiled_regex.findall(line)
            for match in matches:
                # Matches of long an short format are counted
                # Therefore check if long format match is empty.
                warning_name = self.get_warning_name(match[6])
                if match[1] != '':
                    warnings.append(
                        compiler_warning.CompilerWarning(
                            match[1], int(match[2]), int(match[3]),
                            match[6].strip().replace(';', '').replace(
                                '\r',
                                '').replace('\n',
                                            '').encode('ascii',
                                                       'ignore').decode(),
                            warning_name, 'compiler'))
                else:
                    warnings.append(
                        compiler_warning.CompilerWarning(
                            match[4], int(match[5]), '',
                            match[6].strip().replace(';', '').replace(
                                '\r',
                                '').replace('\n',
                                            '').encode('ascii',
                                                       'ignore').decode(),
                            warning_name, 'compiler'))
            matches = self.compiled_regex_unknown_warning.findall(line)
            for match in matches:
                warning_name = self.get_warning_name(match)
                warnings.append(
                    compiler_warning.CompilerWarning("UnKnownWarnings",
                                                     "NA",
                                                     "NA",
                                                     match.strip().encode(
                                                         'ascii',
                                                         'ignore').decode(),
                                                     warning_name,
                                                     domain='compiler'))
            linker_matches = self.compiled_regex_linker_warning.findall(line)
            for match in linker_matches:
                warnings.append(
                    compiler_warning.CompilerWarning('UnKnownWarnings',
                                                     'NA',
                                                     'NA',
                                                     match[1].strip().encode(
                                                         'ascii',
                                                         'ignore').decode(),
                                                     domain='linker'))

        return warnings
