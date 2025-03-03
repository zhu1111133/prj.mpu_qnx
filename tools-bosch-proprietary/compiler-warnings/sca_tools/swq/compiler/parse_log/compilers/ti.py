""" TI Compiler Class """
from swq.compiler.parse_log.compilers import base
from swq.compiler.parse_log import compiler_warning


class Compiler(base.CompilerBase):
    """ Compiler implementation for TI compiler"""
    def __init__(self):
        name = "ti"
        # TI long warning diagnostics format
        line_regex_long_ti = r'"(\S*)", line (\d+):'
        warning_regex_long_ti = r'warning:\s?(.+)'
        warnings_long_ti = f"{line_regex_long_ti} {warning_regex_long_ti}"

        regex = warnings_long_ti

        regex_unknown_warnings = \
            r'"(\S*)", At (end) of source: warning #(.*?):([^\n]*)'
        linker_warning_regex = \
            r'\[(elxr)\] \(warning #([^\)]*)\)(.*)\(([^)]*)\.o\)([^\n]*)'
        super().__init__(name, regex, regex_unknown_warnings, True, None,
                         linker_warning_regex)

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
                message = match[2].strip().replace(';', '').replace(
                    '\r', '').replace('\n', '')
                warnings.append(
                    compiler_warning.CompilerWarning(match[0], int(match[1]),
                                                     None, message, None,
                                                     'compiler'))

            matches = self.compiled_regex_unknown_warning.findall(line)
            for match in matches:
                message = match[2].strip().replace(';', '').replace(
                    '\r', '').replace('\n', '')
                warnings.append(
                    compiler_warning.CompilerWarning(match[0], 0, None,
                                                     message, None,
                                                     'compiler'))

            matches = self.compiled_regex_linker_warning.findall(line)
            for match in matches:
                filename = match[3].strip(".o")
                filepath = filemapping.get(filename) or filename
                warnings.append(
                    compiler_warning.CompilerWarning(
                        filepath, match[0], None,
                        (match[2] + match[4]).strip().replace(';', '').replace(
                            '\r', '').replace('\n', ''), match[1], 'linker'))
                message = (match[2] + match[4]).strip().replace(
                    ';', '').replace('\r', '').replace('\n', '')
                warnings.append(
                    compiler_warning.CompilerWarning(filepath, match[0], None,
                                                     message, match[1],
                                                     'linker'))

        return warnings
