# =============================================================================
#  C O P Y R I G H T
# -----------------------------------------------------------------------------
#  Copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
#
#  This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
#  distribution is an offensive act against international law and may be
#  prosecuted under federal law. Its content is company confidential.
# =============================================================================
#  Filename: test_command_utils.py
# ----------------------------------------------------------------------------
"""Tests for command runner utils"""

from unittest import TestCase
from unittest.mock import patch
from shlex import split as shlex_split

from swq.common.command import command_utils


class TestCommandUtils(TestCase):
    """TestCommandUtils class"""
    def setUp(self) -> None:
        self.command_list = ['foo', 'pos_arg', '--bar', 'bar_value']
        self.command_str = 'foo pos_arg --bar bar_value'
        self.encoding = 'UTF-8'

    def test_get_os_specific_command_format(self):
        """Tests get_os_specific_command_format()"""
        with patch('swq.common.command.command_utils.IS_WINDOWS', True):
            expected_result = self.command_list
            result = command_utils.get_os_specific_command_format(
                self.command_list)
            self.assertEqual(result, expected_result)

            expected_result = self.command_str
            result = command_utils.get_os_specific_command_format(
                self.command_str)
            self.assertEqual(result, expected_result)

        with patch('swq.common.command.command_utils.IS_WINDOWS', False):
            expected_result = shlex_split(self.command_str)
            result = command_utils.get_os_specific_command_format(
                self.command_str)
            self.assertEqual(result, expected_result)

            expected_result = self.command_list
            result = command_utils.get_os_specific_command_format(
                self.command_list)
            self.assertEqual(result, expected_result)

    @patch('sys.stderr', spec=['buffer'])
    @patch('sys.stdout', spec=['buffer'])
    @patch('codecs.getwriter')
    def test_ensure_utf8_stdout_call_once(self, mocked_getwriter,
                                          mocked_stdout, mocked_stderr):
        """Tests ensure_utf8_stdout_call_once()"""
        command_utils.ensure_utf8_stdout_call_once()
        mocked_getwriter.assert_not_called()

        mocked_stdout.encoding = self.encoding
        mocked_stderr.encoding = self.encoding

        command_utils.ensure_utf8_stdout_call_once()
        mocked_getwriter.assert_not_called()

        mocked_stdout.encoding = 'abc-8'

        command_utils.ensure_utf8_stdout_call_once()
        mocked_getwriter.assert_called_once_with('utf-8')
