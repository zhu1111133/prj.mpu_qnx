# =============================================================================
#  C O P Y R I G H T
# -----------------------------------------------------------------------------
#  Copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
#
#  This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
#  distribution is an offensive act against international law and may be
#  prosecuted under federal law. Its content is company confidential.
# =============================================================================
#  Filename: test_qac_baseline.py
# ----------------------------------------------------------------------------
""" Tests for qac/baseline.py """

from unittest import TestCase, mock
from unittest.mock import patch
from swq.qac import baseline
from swq.qac.constants import BASELINE_FILE_NAME


class TestQacBaseline(TestCase):
    """ TestQacBaseline class """
    def setUp(self):
        self.config = mock.Mock(
            baseline_dirpath='path/to/baseline/dir',
            target_baseline_folder='path/to/target/baseline/dir')

    def test_retrieve_validate_baseline_file(self):
        """Tests retrieve_validate_baseline_file()"""
        with patch.object(
            baseline,
            'retrieve_file_from_remote_resource') \
                as mocked_retrieve_file_from_remote_resource, \
            patch.object(
                baseline,
                'validate_baseline_file') \
                    as mocked_validate_baseline_file, \
            patch.object(baseline, 'os_path') as mocked_os_path, \
            patch.object(baseline, 'copy_file') as mocked_copy_file:

            os_path_return_value = f'mocked/path/{BASELINE_FILE_NAME}'

            # baseline_dirpath is set, baseline will be retrieved
            # from remote resource with required validation
            mocked_os_path.join.return_value = os_path_return_value
            mocked_retrieve_file_from_remote_resource.return_value = (
                self.config.target_baseline_folder, True)

            baseline.retrieve_validate_baseline_file(self.config)

            mocked_retrieve_file_from_remote_resource.assert_called_once_with(
                self.config.baseline_dirpath,
                self.config.target_baseline_folder, BASELINE_FILE_NAME)
            mocked_os_path.join.assert_called_once_with(
                self.config.target_baseline_folder, BASELINE_FILE_NAME)
            mocked_validate_baseline_file.assert_called_once_with(
                os_path_return_value)
            mocked_copy_file.assert_not_called()

            # reset mocks
            mocked_retrieve_file_from_remote_resource.reset_mock()
            mocked_validate_baseline_file.reset_mock()
            mocked_os_path.reset_mock()

            # baseline_dirpath is set, baseline will be retrieved
            # from remote resource without required validation
            mocked_os_path.join.return_value = os_path_return_value
            mocked_retrieve_file_from_remote_resource.return_value = (
                self.config.target_baseline_folder, False)

            baseline.retrieve_validate_baseline_file(self.config)

            mocked_retrieve_file_from_remote_resource.assert_called_once_with(
                self.config.baseline_dirpath,
                self.config.target_baseline_folder, BASELINE_FILE_NAME)
            mocked_validate_baseline_file.assert_not_called()
            mocked_os_path.join.assert_not_called()
            mocked_copy_file.assert_not_called()

            # reset mocks
            mocked_retrieve_file_from_remote_resource.reset_mock()
            mocked_validate_baseline_file.reset_mock()
            mocked_os_path.reset_mock()

            # baseline_dirpath is set, baseline will not be retrieved
            # from remote resource with required validation
            mocked_os_path.join.return_value = os_path_return_value
            mocked_retrieve_file_from_remote_resource.return_value = (
                self.config.baseline_dirpath, True)

            baseline.retrieve_validate_baseline_file(self.config)

            mocked_retrieve_file_from_remote_resource.assert_called_once_with(
                self.config.baseline_dirpath,
                self.config.target_baseline_folder, BASELINE_FILE_NAME)
            mocked_validate_baseline_file.assert_called_once_with(
                os_path_return_value)
            mocked_os_path.join.assert_called_with(
                self.config.target_baseline_folder, BASELINE_FILE_NAME)
            mocked_copy_file.assert_called_once_with(os_path_return_value,
                                                     os_path_return_value)

            # reset mocks
            mocked_os_path.reset_mock()
            mocked_retrieve_file_from_remote_resource.reset_mock()
            mocked_validate_baseline_file.reset_mock()
            mocked_copy_file.reset_mock()

            # baseline_dirpath is not set
            self.config.baseline_dirpath = ''

            baseline.retrieve_validate_baseline_file(self.config)

            mocked_retrieve_file_from_remote_resource.assert_not_called()
            mocked_validate_baseline_file.assert_not_called()
            mocked_os_path.join.assert_not_called()
            mocked_copy_file.assert_not_called()

    def test_set_baseline(self):
        """Tests set_baseline()"""
        with patch.object(baseline, 'qac_commands') \
            as mocked_qac_commands, \
            patch.object(baseline, 'os_path') as mocked_os_path:
            # baseline_filepath does not exist
            mocked_os_path.exists.return_value = False
            baseline.set_baseline(self.config)
            mocked_qac_commands.setup_baseline.assert_not_called()

            # baseline_filepath exists
            mocked_os_path.exists.return_value = True
            baseline.set_baseline(self.config)
            mocked_qac_commands.setup_baseline.assert_called_once_with(
                self.config, self.config.target_baseline_folder)
