# =============================================================================
#  C O P Y R I G H T
# -----------------------------------------------------------------------------
#  Copyright (c) 2023 by Robert Bosch GmbH. All rights reserved.
#
#  This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
#  distribution is an offensive act against international law and may be
#  prosecuted under federal law. Its content is company confidential.
# =============================================================================
#  Filename: test_state_exporter.py
# ----------------------------------------------------------------------------
""" Tests for qac/exporters/state_exporter.py """

from unittest import TestCase, mock
from unittest.mock import patch
from swq.qac.exporters import state_exporter


class TestQacStateExporter(TestCase):  # pylint:disable=R0902
    """ TestQacStateExporter class """
    def setUp(self):
        self.config = mock.Mock(qac_project_path='qac/project')

        self.patcher_if_project_exists = patch.object(
            state_exporter, 'check_if_project_exists')
        self.check_if_project_exists = self.patcher_if_project_exists.start(
        )
        self.patcher_create_state_file = patch.object(state_exporter,
                                                      'create_state_file')
        self.create_state_file = self.patcher_create_state_file.start()
        self.patcher_export_reports = patch.object(state_exporter,
                                                   'export_reports')
        self.export_reports = self.patcher_export_reports.start()
        self.patcher_validate_results = patch.object(
            state_exporter, 'validate_analysis_results')
        self.validate_analysis_results = self.patcher_validate_results.start()

    def tearDown(self) -> None:
        self.patcher_if_project_exists.stop()
        self.patcher_create_state_file.stop()
        self.patcher_export_reports.stop()
        self.patcher_validate_results.stop()
        return super().tearDown()

    def test_qac_state(self):
        """ Test qac_state """
        state_exporter.qac_state(self.config)
        self.validate_analysis_results.assert_called_once()
        self.create_state_file.assert_called_once()
        self.export_reports.assert_called_once()

    def test_qac_export_state(self):
        """ Test qac_export_state """
        state_exporter.qac_export_state(self.config)
        self.validate_analysis_results.assert_not_called()
        self.check_if_project_exists.assert_called_once()
        self.export_reports.assert_called_once()
