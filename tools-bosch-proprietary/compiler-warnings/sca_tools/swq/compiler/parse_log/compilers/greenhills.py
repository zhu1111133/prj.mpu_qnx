""" Greenhills Compiler Class """
from swq.compiler.parse_log.compilers import base
from swq.compiler.parse_log import compiler_warning


class Compiler(base.CompilerBase):
    """ Compiler implementation for greenhills compiler"""
    def __init__(self):
        name = "greenhills"

        # GHS long warning diagnostics format
        line_regex_long = r'"(\S*)", line (\d+):'
        warning_regex_long = r'warning (.*?):\s[\r\n]*([^^]*?)(?:\^|\n{4})'
        warnings_long = f"{line_regex_long} {warning_regex_long}"

        # GHS short warning diagnostics format
        line_regex_short = r'"(\S*)", line (\d+) \(col. (\d+)\):'
        warning_regex_short = r'warning (.*?):(.*)'
        warnings_short = f"{line_regex_short} {warning_regex_short}"

        # Match long OR short diagnostics format
        regex = f"{warnings_long}|{warnings_short}"

        regex_unknown_warnings = \
            r'"(\S*)", At (end) of source: warning #(.*?):([^\n]*)'
        linker_warning_regex = \
            r'\[(elxr)\] \(warning #([^\)]*)\)' \
            r'((?:.*)\((?:[^)]*)\.(?:o|obj)\)(?:[^\n]*))'
        linker_filename_regex = r'\(([^)]*)\.(?:o|obj)\)'
        super().__init__(name, regex, regex_unknown_warnings, True, None,
                         linker_warning_regex, linker_filename_regex)

    def get_linker_warning_filename(self, line):
        """
        Extracts file names from the compiler warnings message of linker type.
        Linker message can contain several different or the same file names
        """
        return set(self.linker_filename_regex.findall(line))

    def get_warnings_from_lines(self, lines, filemapping):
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
                if match[0] == '':
                    _message = match[8].strip().replace(';', '').replace(
                        '\r', '').replace('\n', '')
                    warnings.append(
                        compiler_warning.CompilerWarning(
                            match[4], int(match[5]), int(match[6]), _message,
                            match[7], 'compiler'))
                else:
                    _message = match[3].strip().replace(';', '').replace(
                        '\r', '').replace('\n', '')
                    warnings.append(
                        compiler_warning.CompilerWarning(
                            match[0], int(match[1]), None, _message, match[2],
                            'compiler'))
            matches = self.compiled_regex_unknown_warning.findall(line)
            for match in matches:
                _message = match[3].strip().replace(';', '').replace(
                    '\r', '').replace('\n', '')
                warnings.append(
                    compiler_warning.CompilerWarning(match[0], match[1], None,
                                                     _message, match[2],
                                                     'compiler'))
            matches = self.compiled_regex_linker_warning.findall(line)
            for match in matches:
                filenames = self.get_linker_warning_filename(match[2])
                for filename in filenames:
                    filepath = filemapping.get(filename) or filename
                    _message = match[2].strip().replace(';', '').replace(
                        '\r', '').replace('\n', '')
                    warnings.append(
                        compiler_warning.CompilerWarning(
                            filepath, match[0], None, _message, match[1],
                            'linker'))

        return warnings
