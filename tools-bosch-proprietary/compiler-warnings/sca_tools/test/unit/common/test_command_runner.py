# =============================================================================
#  C O P Y R I G H T
# -----------------------------------------------------------------------------
#  Copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
#
#  This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
#  distribution is an offensive act against international law and may be
#  prosecuted under federal law. Its content is company confidential.
# =============================================================================
#  Filename: test_command_runner.py
# ----------------------------------------------------------------------------
"""Tests for external command runner"""

import tempfile

from unittest import mock, TestCase
from unittest.mock import patch

from swq.common.command import command_runner
from swq.common.command.command_runner import ProcessOptions
from swq.common.return_codes import RC_CMD_FAILED


# pylint: disable=W0212
class TestCommandRunner(TestCase):
    """TestCommandRunner class"""
    def setUp(self):
        self.stdout_mock = None
        self.process_result = None
        self.command_list = ['foo', 'pos_arg', '--bar', 'bar_value']
        self.command_str = 'foo pos_arg --bar bar_value'
        self.process_options = ProcessOptions(shell=True,
                                              fail_fast=True,
                                              use_logger=False,
                                              output_filepath=None)

    def mocked_stdout(self):
        """ Mock Popen stdout """
        self.stdout_mock = tempfile.NamedTemporaryFile(delete=False)
        self.stdout_mock.write(b'STDOUT (mocked)')
        self.stdout_mock.seek(0)
        return self.stdout_mock

    def test_default_process_options_parameters(self):
        """Tests that process options uses default parameters"""
        process_options = ProcessOptions()

        self.assertEqual(process_options.fail_fast, True)
        self.assertEqual(process_options.use_logger, True)
        self.assertEqual(process_options.shell, False)
        self.assertEqual(process_options.silent, False)
        self.assertEqual(process_options.output_filepath, None)
        self.assertEqual(process_options.cwd, None)

    @patch('swq.common.command.command_runner.Popen')
    @patch('swq.common.command.command_runner.PIPE')
    @patch('swq.common.command.command_runner.STDOUT')
    def test_run_command_full_flow(self, mocked_stdout, mocked_pipe,
                                   mocked_popen):
        """Tests full from run_command() public method
        down to Popen call"""
        self.process_options = ProcessOptions(silent=True)
        expected_output = 'STDOUT (mocked)'
        expected_result = (expected_output, 0)
        process = mocked_popen.return_value
        process.stdout = self.mocked_stdout()
        process.returncode = 0

        result = command_runner.run_command(self.command_list,
                                            self.process_options)

        mocked_popen.assert_called_once_with(self.command_list,
                                             stdout=mocked_pipe,
                                             stderr=mocked_stdout,
                                             shell=self.process_options.shell,
                                             cwd=self.process_options.cwd)

        self.assertEqual(result, expected_result)

    @patch('swq.common.command.command_runner._print_process_parameters')
    @patch('swq.common.command.command_runner._prepare_and_run_command')
    @patch('swq.common.command.command_runner._handle_failed_process')
    def test_run_command(self, mocked_handle_failed_process,
                         mocked_prepare_and_run_command, _):
        """Tests run_command()"""
        # Test with non-default options
        result = command_runner.run_command(self.command_list,
                                            self.process_options)

        mocked_prepare_and_run_command.assert_called_once_with(
            self.command_list, self.process_options)
        mocked_handle_failed_process.assert_called_once_with(
            mocked_prepare_and_run_command.return_value,
            self.process_options.fail_fast)

        mocked_prepare_and_run_command.reset_mock()

        # Test with default options
        expected_result = ('STDOUT (mocked)', 0)
        mocked_prepare_and_run_command.return_value = expected_result

        result = command_runner.run_command(self.command_list)

        mocked_prepare_and_run_command.assert_called_once_with(
            self.command_list, ProcessOptions())
        self.assertEqual(result, expected_result)

        mocked_prepare_and_run_command.reset_mock()

        # Test with exception raised
        with patch('swq.common.command.command_runner.log_and_exit')\
                as mocked_log_and_exit:
            mocked_log_and_exit.side_effect = SystemExit
            with self.assertRaises(SystemExit):
                mocked_prepare_and_run_command.side_effect = OSError
                self.assertRaises(
                    command_runner.run_command(self.command_list), OSError)

            mocked_log_and_exit.assert_called_once_with(RC_CMD_FAILED)

    @patch('swq.common.command.command_runner.get_os_specific_command_format')
    @patch('swq.common.command.command_runner._open_output_file')
    @patch('swq.common.command.command_runner._spawn_process')
    @patch('swq.common.command.command_runner._close_output_file')
    def test_prepare_and_run_command(self, mocked_close_output_file,
                                     mocked_spawn_process,
                                     mocked_open_output_file,
                                     mocked_get_os_specific_command_format):
        """Tests _prepare_and_run_command()"""
        self.process_options = ProcessOptions(output_filepath='foo/bar')
        mocked_get_os_specific_command_format.return_value = 'foo bar'
        mocked_open_output_file.return_value = object

        command_runner._prepare_and_run_command(self.command_list,
                                                self.process_options)

        mocked_get_os_specific_command_format.assert_called_once_with(
            self.command_list)
        mocked_open_output_file.assert_called_once_with(
            self.process_options.output_filepath)
        mocked_spawn_process.assert_called_once_with(
            mocked_get_os_specific_command_format.return_value,
            self.process_options, mocked_open_output_file.return_value)
        mocked_close_output_file.assert_called_once_with(
            mocked_open_output_file.return_value)

    @patch('swq.common.command.command_runner.Popen')
    @patch('swq.common.command.command_runner.PIPE')
    @patch('swq.common.command.command_runner.STDOUT')
    def test_spawn_process(self, mocked_stdout, mocked_pipe, mocked_popen):
        """Tests _spawn_process()"""

        expected_output = 'STDOUT (mocked)'
        expected_result = (expected_output, 0)
        output_file = None
        process = mocked_popen.return_value
        process.stdout = self.mocked_stdout()
        process.returncode = 0

        with patch('swq.common.command.command_runner.print') as mock_print:

            result = command_runner._spawn_process(self.command_list,
                                                   self.process_options,
                                                   output_file)

            mocked_popen.assert_called_once_with(
                self.command_list,
                stdout=mocked_pipe,
                stderr=mocked_stdout,
                shell=self.process_options.shell,
                cwd=self.process_options.cwd)

            self.assertEqual(result, expected_result)
            mock_print.assert_called()
            mock_print.reset_mock()

            self.process_options = ProcessOptions(use_logger=True)
            process.stdout = self.mocked_stdout()
            result = command_runner._spawn_process(self.command_list,
                                                   self.process_options,
                                                   output_file)
            self.assertEqual(result, expected_result)
            mock_print.assert_not_called()

            output_file = mock.Mock()

            self.process_options = ProcessOptions(silent=True)
            process.stdout = self.mocked_stdout()
            result = command_runner._spawn_process(self.command_list,
                                                   self.process_options,
                                                   output_file)
            self.assertEqual(result, expected_result)
            mock_print.assert_not_called()
            output_file.write.assert_called_with(f"{expected_output}\n")

    @patch('swq.common.command.command_runner.shlex_join')
    @patch('swq.common.command.command_runner.list2cmdline')
    def test_to_command_line(self, mocked_list2cmdline, mocked_shlex_join):
        """Tests _to_command_line()"""
        with patch('swq.common.command.command_runner.IS_WINDOWS', True):
            command_runner._print_process_parameters(self.command_list,
                                                     self.process_options)

            mocked_list2cmdline.assert_called_once_with(self.command_list)
            mocked_shlex_join.assert_not_called()
            mocked_list2cmdline.reset_mock()

        with patch('swq.common.command.command_runner.IS_WINDOWS', False):
            command_runner._print_process_parameters(self.command_list,
                                                     self.process_options)

            mocked_shlex_join.assert_called_once_with(self.command_list)
            mocked_list2cmdline.assert_not_called()
            mocked_shlex_join.reset_mock()

        command_runner._print_process_parameters(self.command_str,
                                                 self.process_options)

        mocked_list2cmdline.assert_not_called()
        mocked_shlex_join.assert_not_called()

    @patch('swq.common.command.command_runner.log_and_exit')
    def test_handle_failed_process(self, mocked_log_and_exit):
        """Tests _handle_failed_process()"""
        self.process_result = ('Output', 1)

        fail_fast = False
        command_runner._handle_failed_process(self.process_result, fail_fast)
        mocked_log_and_exit.assert_not_called()

        fail_fast = True
        command_runner._handle_failed_process(self.process_result, fail_fast)
        mocked_log_and_exit.assert_called_once_with(RC_CMD_FAILED)
