# =============================================================================
#  C O P Y R I G H T
# -----------------------------------------------------------------------------
#  Copyright (c) 2023 by Robert Bosch GmbH. All rights reserved.
#
#  This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
#  distribution is an offensive act against international law and may be
#  prosecuted under federal law. Its content is company confidential.
# =============================================================================
#  Filename: test_qac_reportutils.py
# ----------------------------------------------------------------------------
""" Tests for qac/qac_utils.py """
from unittest import TestCase, mock
from unittest.mock import patch

from swq.common.return_codes import RC_SUCCESS
from swq.qac import qac_utils


class TestQacReportUtils(TestCase):
    """TestQacReportUtils class
    Tests for report related functions in swq.qac.qac_utils"""
    def setUp(self):
        def mock_exists(filepath):
            if filepath in (self.exist_file, self.notempty_file):
                return True
            return False

        def mock_getsize(filepath):
            return filepath == self.notempty_file

        self.config = mock.Mock(
            reuse_analyze_list=False,
            analyze_list=None,
            actual_analyze_list='path/to/actual/analyze.txt')
        self.not_exist_file = 'path/not/exist.ext'
        self.exist_file = 'file/exists.ext'
        self.notempty_file = 'file/notempty.ext'

        mock_path = mock.Mock(exists=mock_exists, getsize=mock_getsize)
        self.path_patcher = patch.object(qac_utils, 'path', new=mock_path)
        self.path_patcher.start()

    def tearDown(self) -> None:
        self.path_patcher.stop()
        return super().tearDown()

    def test_get_analyze_list_file(self):
        """ Tests get_analyze_list_file """
        actual = qac_utils.get_analyze_list_file(self.config)
        self.assertIsNone(actual)

        expected = 'path/to/analyze_list.txt'
        self.config.analyze_list = expected
        actual = qac_utils.get_analyze_list_file(self.config)
        self.assertEqual(expected, actual)

        expected = self.config.actual_analyze_list
        self.config.reuse_analyze_list = True
        actual = qac_utils.get_analyze_list_file(self.config)
        self.assertEqual(expected, actual)

    def test_exit_if_file_empty_or_not_exist(self):
        """ Tests exit_if_file_empty_or_not_exist """
        with patch.object(qac_utils, 'log_and_exit') as mock_exit:
            filepath = None
            qac_utils.exit_if_file_empty_or_not_exist(filepath)
            mock_exit.assert_not_called()

            filepath = self.not_exist_file
            qac_utils.exit_if_file_empty_or_not_exist(filepath)
            mock_exit.assert_called_with(RC_SUCCESS)
            mock_exit.reset_mock()

            filepath = self.exist_file
            qac_utils.exit_if_file_empty_or_not_exist(filepath)
            mock_exit.assert_called_once_with(RC_SUCCESS)
            mock_exit.reset_mock()

            filepath = self.notempty_file
            qac_utils.exit_if_file_empty_or_not_exist(filepath)
            mock_exit.assert_not_called()
