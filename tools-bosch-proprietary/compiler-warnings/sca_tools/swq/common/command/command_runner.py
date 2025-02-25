# =============================================================================
#  C O P Y R I G H T
# -----------------------------------------------------------------------------
#  Copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
#
#  This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
#  distribution is an offensive act against international law and may be
#  prosecuted under federal law. Its content is company confidential.
# =============================================================================
#  Filename: command_runner.py
# ----------------------------------------------------------------------------
"""Common module for running external command"""

from collections import namedtuple
from subprocess import Popen, STDOUT, PIPE, list2cmdline
from time import time
from os import getcwd as os_getcwd
from typing import TextIO, Tuple
from sys import version_info

from swq.common.return_codes import log_and_exit, RC_CMD_FAILED
from swq.common.filesystem.filesystem_utils import open_t
from swq.common.logger import LOGGER
from swq.common.command.command_utils import get_os_specific_command_format
from swq.common.constants import IS_WINDOWS

if version_info >= (3, 8):
    from shlex import join as shlex_join
else:
    from shlex import quote as shlex_quote

    def shlex_join(split_command):
        """Return a shell-escaped string from *split_command*."""
        return ' '.join(shlex_quote(arg) for arg in split_command)


_OPTION_NAMES = ('fail_fast', 'cwd', 'use_logger', 'silent', 'shell',
                 'output_filepath')

OptionDefaults = namedtuple('OptionDefaults', _OPTION_NAMES)
_option_default_values = OptionDefaults(fail_fast=True,
                                        cwd=None,
                                        use_logger=True,
                                        silent=False,
                                        shell=False,
                                        output_filepath=None)

ProcessOptions = namedtuple('ProcessOptions',
                            _OPTION_NAMES,
                            defaults=_option_default_values)


def run_command(command, command_options=ProcessOptions()) -> Tuple[str, int]:
    """Runs command and gets its output result"""
    _print_process_parameters(command, command_options)

    try:
        _result = _prepare_and_run_command(command, command_options)
    except OSError as os_exception:
        LOGGER.error(os_exception)
        log_and_exit(RC_CMD_FAILED)

    _handle_failed_process(_result, command_options.fail_fast)

    return _result


def _prepare_and_run_command(command, process_options) -> Tuple[str, int]:
    """Applies necessary options, prepares and executes command"""

    _command = get_os_specific_command_format(command)

    output_file = _open_output_file(process_options.output_filepath)

    try:
        _result = _spawn_process(_command, process_options, output_file)
    finally:
        _close_output_file(output_file)

    return _result


def _spawn_process(command_string_or_list, process_options,
                   output_file: TextIO):
    """Spawns process and prints output, alternatively writes output
    to file"""
    start_time = time()
    command_process = Popen(command_string_or_list,
                            stdout=PIPE,
                            stderr=STDOUT,
                            shell=process_options.shell,
                            cwd=process_options.cwd)

    subprocess_output = (_decode_and_redirect_to_outputs(
        line, process_options,
        output_file) for line in iter(command_process.stdout.readline, b''))

    output = '\n'.join(list(subprocess_output))

    command_process.stdout.close()
    command_process.wait()
    end_time = time()

    print_message = LOGGER.info if command_process.returncode == 0 \
        else LOGGER.error

    print_message("Process finished in %s with return code %s",
                  end_time - start_time, command_process.returncode)

    return (output, command_process.returncode)


def _handle_failed_process(process_result, fail_fast):
    output, return_code = process_result
    if return_code != 0:
        LOGGER.error(output)
        if fail_fast:
            log_and_exit(RC_CMD_FAILED)


def _decode_and_redirect_to_outputs(line, process_options,
                                    output_file: TextIO):
    """Decodes command output in UTF8 and prints to standard output,
    alternatively writes to output file"""
    line_utf8 = line.decode('utf-8', errors='ignore').rstrip()
    if not process_options.silent:
        if process_options.use_logger:
            LOGGER.info_noformat('%s', line_utf8)
        else:
            print('{}'.format(line_utf8))
    if output_file:
        output_file.write('{}\n'.format(line_utf8))

    return line_utf8


def _print_process_parameters(command, options):
    """Logs the command and process options"""
    plain_command = to_command_line(command)

    LOGGER.info(
        "Command: %s\n Process Options: current_dir=%s, "
        "fail_fast=%s, shell=%s, use_logger=%s, silent=%s, "
        "output_filepath=%s, cwd=%s", plain_command, os_getcwd(),
        options.fail_fast, options.shell, options.use_logger, options.silent,
        options.output_filepath, options.cwd)


def to_command_line(command):
    """Converts input data to command line string"""
    if isinstance(command, list):
        _plain_command = list(map(str, command))
        if IS_WINDOWS:
            plain_command = list2cmdline(_plain_command)
        else:
            plain_command = shlex_join(_plain_command)
    else:
        plain_command = command

    return plain_command


def _open_output_file(filepath):
    """Opens file to write command output and returns file object"""
    if filepath:
        return open_t(filepath, mode='w')

    return None


def _close_output_file(output_file):
    """Closes file object"""
    if output_file:
        output_file.close()
