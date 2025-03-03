# =============================================================================
#  C O P Y R I G H T
# -----------------------------------------------------------------------------
#  Copyright (c) 2020 by Robert Bosch GmbH. All rights reserved.
#
#  This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
#  distribution is an offensive act against international law and may be
#  prosecuted under federal law. Its content is company confidential.
# =============================================================================
# Filename: 	test_filter_qaview.py
# Author(s): 	Andre Silva (CC-AD/ESW4)
# ----------------------------------------------------------------------------
"""Tests for qac/filter_qaview.py"""

from unittest import TestCase, mock
from unittest.mock import patch
from qac.filter_qaview import filter_qaview_entrypoint


class TestFilterQAVIEW(TestCase):
    """TestFilterQAVIEW class"""
    def setUp(self):
        self.config = mock.Mock(qaview_csv='foo.csv',
                                ignore_ids=None,
                                fail_0=0,
                                fail_1=0,
                                fail_2=0,
                                fail_3=0,
                                fail_4=0,
                                fail_5=0,
                                fail_6=0,
                                fail_7=0,
                                fail_8=0,
                                fail_9=0)

        self.csv_data = 'Filename,Line number,Column number,\
Producer component:Message number,Message text,Severity,\
Suppression type bitmask,Suppression justification,Rule Group,\
Rule text\npath/to/header,1,1,producer,Message text,9,0,,\
"Rules,severitylevels","R1,severitylevel9"\npath/to/cpp,1,1,producer,\
Message text,6,0,,"Rule 01,severitylevels","DCL51-CPP,severitylevel6"'

        self.issues_list = mock.Mock(total_number_of_severitylevel0=0,
                                     open_number_of_severitylevel0=0,
                                     total_number_of_severitylevel1=0,
                                     open_number_of_severitylevel1=0,
                                     total_number_of_severitylevel2=0,
                                     open_number_of_severitylevel2=0,
                                     total_number_of_severitylevel3=0,
                                     open_number_of_severitylevel3=0,
                                     total_number_of_severitylevel4=0,
                                     open_number_of_severitylevel4=0,
                                     total_number_of_severitylevel5=0,
                                     open_number_of_severitylevel5=0,
                                     total_number_of_severitylevel6=1,
                                     open_number_of_severitylevel6=1,
                                     total_number_of_severitylevel7=0,
                                     open_number_of_severitylevel7=0,
                                     total_number_of_severitylevel8=0,
                                     open_number_of_severitylevel8=0,
                                     total_number_of_severitylevel9=2,
                                     open_number_of_severitylevel9=2,
                                     project_total_warnings=2,
                                     project_open_warnings=2)

    def test_filter_qaview_entrypoint_without_exceptions(self):
        """Test filter_qaview_entrypoint without exceptions"""

        with patch('qac.filter_qaview.LOGGER') as mocked_logger, \
                patch('common.config.config_parser_utils.open',
                      new_callable=mock.mock_open,
                      read_data=self.csv_data) as mocked_open,\
                patch('qac.filter_qaview.file_has_problems') as mocked_check,\
                patch('qac.filter_qaview.list_of_open_issue_level') \
                as mocked_list,\
                patch('qac.filter_qaview.count_number_of_issues') \
                as mocked_count,\
                patch('qac.filter_qaview.print_issues') as mocked_print:

            mocked_list.return_value = 0
            mocked_check.return_value = 0
            mocked_count.return_value = self.issues_list
            mocked_print.return_value = 0

            handlers = (
                mocked_open.return_value,
                mock.mock_open(read_data=self.csv_data).return_value,
            )
            mocked_open.side_effect = handlers

            filter_qaview_entrypoint(self.config)

            mocked_open.assert_called_with('foo.csv',
                                           buffering=1,
                                           closefd=True,
                                           encoding='utf-8',
                                           errors='replace',
                                           mode='rt',
                                           newline=None,
                                           opener=None)

            mocked_list.assert_called_with(self.issues_list, {})
            mocked_print.assert_called_with(self.issues_list)
            mocked_check.assert_called_with(self.config.qaview_csv)
            mocked_logger.error.assert_not_called()

    def test_filter_qaview_entrypoint_with_file_not_found_exception(self):
        """Test filter_qaview_entrypoint with file not found exceptions"""

        with patch('qac.filter_qaview.LOGGER') as mocked_logger, \
                patch('common.config.config_parser_utils.open',
                      new_callable=mock.mock_open,
                      read_data=self.csv_data) as mocked_open,\
                patch('qac.filter_qaview.file_has_problems') as mocked_check,\
                self.assertRaises(SystemExit):
            mocked_check.return_value = 1

            handlers = (
                mocked_open.return_value,
                mock.mock_open(read_data=self.csv_data).return_value,
            )
            mocked_open.side_effect = handlers

            filter_qaview_entrypoint(self.config)

        mocked_check.assert_called_with(self.config.qaview_csv)
        mocked_logger.error.assert_called()

    def test_filter_qaview_entrypoint_with_faildict(self):
        """Test filter_qaview_entrypoint with fail dict"""

        self.config.fail_9 = 2

        with patch('qac.filter_qaview.LOGGER') as mocked_logger, \
                patch('common.config.config_parser_utils.open',
                      new_callable=mock.mock_open,
                      read_data=self.csv_data) as mocked_open,\
                patch('qac.filter_qaview.file_has_problems') as mocked_check,\
                patch('qac.filter_qaview.list_of_open_issue_level') \
                as mocked_list,\
                patch('qac.filter_qaview.count_number_of_issues') \
                as mocked_count,\
                patch('qac.filter_qaview.print_issues') as mocked_print,\
                patch('qac.filter_qaview.log_and_exit') as mocked_log_exit:

            mocked_list.return_value = ['foo', 'bar']
            mocked_count.return_value = self.issues_list
            mocked_print.return_value = 0
            mocked_log_exit.return_value = 0
            mocked_check.return_value = 0

            handlers = (
                mocked_open.return_value,
                mock.mock_open(read_data=self.csv_data).return_value,
            )
            mocked_open.side_effect = handlers

            filter_qaview_entrypoint(self.config)

            mocked_check.assert_called_with(self.config.qaview_csv)
            mocked_log_exit.assert_called()
