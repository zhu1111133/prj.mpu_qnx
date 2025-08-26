""" Tests for coverity/exporters/state_exporter.py """

from json import loads
from unittest import TestCase, mock
from unittest.mock import patch
from coverity.exporters import state_exporter


class TestCoverityStateExporter(TestCase):
    """ TestCoverityStateExporter class """
    def setUp(self):
        self.config = mock.Mock(webapi_url='localhost',
                                webapi_view_name='test',
                                webapi_project_name='test_project',
                                webapi_coverity_user='user',
                                webapi_coverity_passcode='pass',
                                include_triage_history=None,
                                triage_store=None)

    def test_read_cov_format_errors(self):
        """ Test read_cov_format_errors """
        json_file = '/foo/bar/export.json'
        json_data = '{"issues": []}'
        expected_return = []
        with patch('coverity.exporters.state_exporter.LOGGER'), \
                patch('coverity.exporters.state_exporter.open_t',
                      new=mock.mock_open()) as mocked_open, \
                patch('coverity.exporters.state_exporter.load') \
                as mock_json_load:
            mock_json_load.return_value = loads(json_data)
            return_value = state_exporter.read_cov_format_errors(json_file)
            mocked_open.assert_called_with(json_file)
            self.assertEqual(return_value, expected_return)

    def test_cov_format_errors_export(self):
        """ Test cov_format_errors_export """
        json_file = '/foo/bar/export.json'
        with patch('coverity.exporters.state_exporter.LOGGER'), \
                patch.object(state_exporter, 'read_cov_format_errors') \
                as mock_read_cov_format_errors, \
                patch.object(state_exporter, '_create_exporter') \
                as mock_create_exporter:
            state_exporter.cov_format_errors_export(self.config, json_file)
            mock_read_cov_format_errors.assert_called_with(json_file)
            mock_create_exporter.assert_called_with(self.config, 'export',
                                                    '/foo/bar')

    def test_read_cov_commit_defects(self):
        """ Test read_cov_commit_defects """
        json_file = '/foo/bar/export.json'
        json_data = '{"issueInfo": []}'
        expected_return = []
        with patch('coverity.exporters.state_exporter.LOGGER'), \
                patch('coverity.exporters.state_exporter.open_t',
                      new=mock.mock_open()) as mocked_open, \
                patch('coverity.exporters.state_exporter.load') \
                as mock_json_load:
            mock_json_load.return_value = loads(json_data)
            return_value = state_exporter.read_cov_commit_defects(json_file)
            mocked_open.assert_called_with(json_file)
            self.assertEqual(return_value, expected_return)

    def test_cov_commit_defects_export(self):
        """ Test cov_commit_defects_export """
        json_file = '/foo/bar/export.json'
        with patch('coverity.exporters.state_exporter.LOGGER'), \
                patch.object(state_exporter, 'read_cov_commit_defects') \
                as mock_read_cov_commit_defects, \
                patch.object(state_exporter, '_create_exporter') \
                as mock_create_exporter:
            state_exporter.cov_commit_defects_export(self.config, json_file)
            mock_read_cov_commit_defects.assert_called_with(json_file)
            mock_create_exporter.assert_called_with(self.config, 'export',
                                                    '/foo/bar')

    @patch.object(state_exporter, '_get_view_contents')
    @patch('coverity.exporters.state_exporter.DefectServiceClient')
    @patch('coverity.exporters.state_exporter.ConfigServiceClient')
    def test_coverity_connect_webapi_export(self, mock_config_service_client,
                                            mock_defect_service_client,
                                            mock_get_view_contents):
        """ Test coverity_connect_webapi_export """
        json_data = {'viewContentsV1': {'columns': [], 'rows': []}}
        json_filepath = 'cov.json'
        with patch('coverity.exporters.state_exporter.LOGGER'), \
                patch(
                    'coverity.exporters.state_exporter.open_t') \
                as mocked_open, \
                patch('coverity.exporters.state_exporter.dump'), \
                patch.object(state_exporter, '_create_exporter'):

            defect_instance = mock_defect_service_client.return_value
            config_instance = mock_config_service_client.return_value
            mock_get_view_contents.return_value = json_data
            state_exporter.coverity_connect_webapi_export(
                self.config, json_filepath)
            mocked_open.assert_called_with(json_filepath, mode='w')
            mock_defect_service_client.assert_not_called()
            mock_config_service_client.assert_not_called()

            json_data = {
                'viewContentsV1': {
                    'columns': [{
                        'name': 'cid'
                    }, {
                        'name': 'status'
                    }],
                    'rows': [{
                        'cid': 708125,
                        'status': 'New'
                    }]
                }
            }
            mock_get_view_contents.return_value = json_data
            self.config.include_triage_history = True
            self.config.triage_store = 'Default'
            state_exporter.coverity_connect_webapi_export(
                self.config, json_filepath)
            mock_defect_service_client.assert_called_with(self.config)
            mock_config_service_client.assert_called_with(self.config)
            defect_instance.client.service.getTriageHistory.assert_not_called()

            json_data['viewContentsV1']['rows'][0]['status'] = 'Triaged'
            mock_get_view_contents.return_value = json_data
            self.config.include_triage_history = True
            self.config.triage_store = 'Default'
            state_exporter.coverity_connect_webapi_export(
                self.config, json_filepath)
            config_instance.client.factory.create.assert_called()
            defect_instance.client.service.getTriageHistory.assert_called()
