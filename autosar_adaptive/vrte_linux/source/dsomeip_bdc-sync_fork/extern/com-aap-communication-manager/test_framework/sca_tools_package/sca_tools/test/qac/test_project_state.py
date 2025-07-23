# =============================================================================
#  C O P Y R I G H T
# -----------------------------------------------------------------------------
#  Copyright (c) 2020 by Robert Bosch GmbH. All rights reserved.
#
#  This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
#  distribution is an offensive act against international law and may be
#  prosecuted under federal law. Its content is company confidential.
# =============================================================================
# Filename: 	test_project_state.py
# Author(s): 	Andre Silva (CC-AD/ESW4)
# ----------------------------------------------------------------------------
""" Tests for qac/project_state.py """

import json
import xml.dom.minidom

from unittest import TestCase, mock
from unittest.mock import patch
from qac import project_state
from qac.project_state import ProjectState
from common.return_codes import RC_EXPORT_FAILED

DEPRECATED_CSV_HEADER_WITH_FILENAME = [
    'Filename', 'Line number', 'Column number',
    'Producer component:Message number', 'Message text', 'Severity',
    'Suppression type bitmask', 'Suppression justification', 'Rule Group',
    'Rule text'
]


class TestProjectState(TestCase):
    """ TestProjectState class """
    def setUp(self):
        self.config = mock.Mock(project_git_commit='123',
                                project_root='project/root',
                                qac_project_path='project/path',
                                cli_version_string=None,
                                compiler_list=["GNU_GCC.cct"],
                                ncf_file='file.ncf',
                                rcf_file='file.rcf',
                                vcf_file='file.vcf',
                                user_messages='messages.xml',
                                project_reports_path='project/reports')
        self.project_state = ProjectState(self.config)

    def test_parse_file_root(self):
        """ Test _parse_file_root """
        with patch('qac.project_state.LOGGER'), \
                patch.object(ProjectState, '_normalize_path'), \
                patch.object(ProjectState, '_generate_consolidated_json') \
                as mock_generate_consolidated_json, \
                patch.object(ProjectState,
                             '_add_violations_per_file_to_dict'), \
                patch.object(ProjectState, '_add_summary_per_file_to_dict'), \
                patch('os.path.exists') as mock_path_exists:

            mock_path_exists.return_value = False
            self.project_state.create()
            mock_generate_consolidated_json.assert_called_with(None)

            xml_content = '<?xml version="1.0" encoding="UTF-8"?>\
<dataroot type="per-file">\
<File path="/src/stack.cpp">\
</File>\
</dataroot>'

            xml_parsed = xml.dom.minidom.parseString(xml_content)
            file_root = xml_parsed.getElementsByTagName('dataroot')[0]
            with patch('xml.dom.minidom.parse') as mock_xml_dom:
                mock_xml_dom.return_value = xml_parsed
                mock_path_exists.return_value = True
                self.project_state.create()
                mock_generate_consolidated_json.assert_called_with(file_root)

    def test_generate_consolidated_json(self):
        """ Test _generate_consolidated_json """
        with patch('qac.project_state.LOGGER'), \
                patch.object(ProjectState, '_normalize_path'), \
                patch.object(ProjectState, '_parse_file_root') \
                as mock_parse_file_root, \
                patch.object(ProjectState,
                             '_add_violations_per_file_to_dict') \
                as mock_add_violations_per_file_to_dict, \
                patch.object(ProjectState, '_add_summary_per_file_to_dict'):

            mock_parse_file_root.return_value = None
            self.project_state.create()
            mock_add_violations_per_file_to_dict.assert_called_with({})
            mock_add_violations_per_file_to_dict.reset_mock()

            xml_content = '<?xml version="1.0" encoding="UTF-8"?>\
<dataroot type="per-file">\
<File path="/src/stack.cpp">\
</File>\
</dataroot>'

            xml_parsed = xml.dom.minidom.parseString(xml_content)
            file_root = xml_parsed.getElementsByTagName('dataroot')[0]
            mock_parse_file_root.return_value = file_root
            self.project_state.create()
            mock_add_violations_per_file_to_dict.assert_called_with({})
            mock_add_violations_per_file_to_dict.reset_mock()

            xml_content = '<?xml version="1.0" encoding="UTF-8"?>\
<dataroot type="per-file">\
<File path="/src/stack.cpp">\
<Json>/project/data/1.json</Json>\
</File>\
</dataroot>'

            json_data = '{}'
            xml_parsed = xml.dom.minidom.parseString(xml_content)
            file_root = xml_parsed.getElementsByTagName('dataroot')[0]
            mock_parse_file_root.return_value = file_root
            with patch('common.config.config_parser_utils.open',
                       new=mock.mock_open(read_data=json_data)):
                self.project_state.create()
                mock_add_violations_per_file_to_dict.assert_called_with({})
                mock_add_violations_per_file_to_dict.reset_mock()

            json_data = '{"key": "value"}'
            with patch('common.config.config_parser_utils.open',
                       new=mock.mock_open(read_data=json_data)), \
                    patch('os.path.normpath') as mock_normpath, \
                    patch.object(ProjectState, '_normalize_path') \
                    as mock_normalize_path, \
                    patch.object(project_state, '_create_file_metrics') \
                    as mock_create_file_metrics:

                mock_normalize_path.return_value = None
                self.project_state.create()
                mock_add_violations_per_file_to_dict.assert_called_with({})
                mock_add_violations_per_file_to_dict.reset_mock()

                filepath = '/src/stack.cpp'
                mock_normpath.return_value = filepath
                mock_normalize_path.return_value = filepath
                mock_create_file_metrics.return_value = 'foo'
                project_data = {}
                project_data[filepath] = mock_create_file_metrics.return_value
                self.project_state.create()
                mock_create_file_metrics.assert_called_with(
                    filepath, json.loads(json_data))
                mock_add_violations_per_file_to_dict.assert_called_with(
                    project_data)
                mock_add_violations_per_file_to_dict.reset_mock()

    def test_get_analysis_csv_values(self):
        """ Test get_analysis_csv_values """

        csv_values = []
        csv_values.append(DEPRECATED_CSV_HEADER_WITH_FILENAME)
        csv_content = [[
            '/src/stack.cpp', '7', '1', 'qacpp-4.5.0:1052',
            'This C style comment, comments out source code.', '5', '0',
            'MCPP Rule 2,severitylevels', 'Rule 2-7-2,severitylevel5'
        ]]
        with patch.object(ProjectState, '_get_csv_analysis') \
                as mock_get_csv_analysis, \
                patch.object(ProjectState, '_normalize_path') \
                as mock_normalize_path:

            mock_get_csv_analysis.return_value = csv_content
            result = self.project_state.get_analysis_csv_values()
            self.assertEqual(result, csv_values)

            csv_content = [[
                '0', '/src/stack.cpp', '7', '1', 'qacpp-4.5.0:1052',
                'This C style comment, comments out source code.', '5', '0',
                'MCPP Rule 2,severitylevels', 'Rule 2-7-2,severitylevel5'
            ]]
            mock_normalize_path.return_value = 'foo/bar'
            expected_csv_content = [
                mock_normalize_path.return_value, '7', '1', 'qacpp-4.5.0:1052',
                'This C style comment, comments out source code.', '5', '0',
                'MCPP Rule 2,severitylevels', 'Rule 2-7-2,severitylevel5'
            ]
            csv_values.append(expected_csv_content)
            mock_get_csv_analysis.return_value = csv_content
            result = self.project_state.get_analysis_csv_values()
            self.assertEqual(result, csv_values)

    @patch.object(project_state, 'export_formatted_project_analysis')
    def test_get_csv_analysis(self, mock_export_formatted_project_analysis):
        """ Test _get_csv_analysis """

        csv_values = []
        csv_values.append(DEPRECATED_CSV_HEADER_WITH_FILENAME)
        with patch.object(ProjectState, '_normalize_path') \
                as mock_normalize_path, \
                patch('qac.project_state.LOGGER'), \
                patch('common.return_codes.sys_exit') as mock_sys_exit:
            mock_normalize_path.return_value = None
            mock_export_formatted_project_analysis.return_value = [
                '0,foo,foo,foo,foo,foo,foo,foo,foo,foo', 0
            ]
            expected_csv_content = [
                None, 'foo', 'foo', 'foo', 'foo', 'foo', 'foo', 'foo', 'foo'
            ]
            csv_values.append(expected_csv_content)
            result = self.project_state.get_analysis_csv_values()
            self.assertEqual(result, csv_values)

            mock_export_formatted_project_analysis.return_value = [
                'foo', RC_EXPORT_FAILED
            ]
            result = self.project_state.get_analysis_csv_values()
            mock_sys_exit.assert_called_with(RC_EXPORT_FAILED)

    def test_add_violations_per_file_to_dict(self):
        """ Test _add_violations_per_file_to_dict """

        with patch('qac.project_state.LOGGER'), \
                patch.object(ProjectState, '_parse_file_root'), \
                patch.object(ProjectState, '_normalize_path') \
                as mock_normalize_path, \
                patch.object(ProjectState, '_generate_consolidated_json') \
                as mock_generate_consolidated_json, \
                patch.object(ProjectState,
                             '_add_summary_per_file_to_dict'), \
                patch.object(ProjectState, '_get_csv_analysis') \
                as mock_get_csv_analysis, \
                patch.object(project_state,
                             '_log_error_if_file_not_in_analysis'):

            csv_content = [[
                '0', '/src/stack.cpp', '7', '1', 'qacpp-4.5.0:1052',
                'This C style comment, comments out source code.', '5', '0',
                'MCPP Rule 2,severitylevels', 'Rule 2-7-2,severitylevel5'
            ]]
            analyzed_file = '/src/stack.cpp'
            analysis = {}
            mock_generate_consolidated_json.return_value = analysis
            mock_get_csv_analysis.return_value = csv_content
            mock_normalize_path.return_value = analyzed_file
            result = self.project_state.create()
            self.assertEqual(
                result['analysis'][analyzed_file]['findings'][0].get('line'),
                '7')
            self.assertEqual(
                result['analysis'][analyzed_file]['findings'][0].get(
                    'column_number'), '1')
            self.assertEqual(
                result['analysis'][analyzed_file]['findings'][0].get(
                    'component_and_message'), 'qacpp-4.5.0:1052')
            self.assertEqual(
                result['analysis'][analyzed_file]['findings'][0].get(
                    'rule_group'), 'Rule 2-7-2,severitylevel5')

    def test_add_summary_per_file_to_dict(self):
        """ Test _add_summary_per_file_to_dict """

        with patch('qac.project_state.LOGGER'), \
                patch.object(ProjectState, '_parse_file_root'), \
                patch.object(ProjectState, '_normalize_path') \
                as mock_normalize_path, \
                patch.object(ProjectState, '_generate_consolidated_json') \
                as mock_generate_consolidated_json, \
                patch.object(ProjectState,
                             '_add_violations_per_file_to_dict'), \
                patch('os.path.exists') as mock_path_exists, \
                patch('xml.dom.minidom.parse') as mock_xml_dom_parse, \
                patch.object(project_state,
                             '_log_error_if_file_not_in_analysis') \
                as mock_log_error_if_file_not_in_analysis, \
                patch.object(ProjectState, '_parse_analyse_logs') \
                as mock_parse_analyse_logs:

            mock_path_exists.return_value = False
            self.project_state.create()
            mock_xml_dom_parse.assert_not_called()

            analyzed_file = '/src/stack.cpp'
            xml_content = '''<?xml version="1.0" encoding="UTF-8"?>
<File>
<Name>{}</Name>
<Severity id="0">0</Severity>
<Severity id="1">0</Severity>
<Severity id="2">0</Severity>
<Severity id="3">0</Severity>
<Severity id="4">0</Severity>
<Severity id="5">1</Severity>
<Severity id="6">0</Severity>
<Severity id="7">0</Severity>
<Severity id="8">0</Severity>
<Severity id="9">0</Severity>
<SeverityTotal>1</SeverityTotal>
<AnalysisErrorCount>0</AnalysisErrorCount>
<AnalysisExitStatus>1</AnalysisExitStatus>
</File>'''.format(analyzed_file)
            analysis = {}
            analysis[analyzed_file] = {'summary': 'foo'}

            mock_path_exists.return_value = True
            mock_generate_consolidated_json.return_value = analysis
            xml_parsed = xml.dom.minidom.parseString(xml_content)
            mock_xml_dom_parse.return_value = xml_parsed
            mock_normalize_path.return_value = analyzed_file
            analysis_output = {}
            analysis_output[analyzed_file] = 'analysis output'
            mock_parse_analyse_logs.return_value = analysis_output
            result = self.project_state.create()
            mock_normalize_path.assert_called_with(analyzed_file)
            mock_log_error_if_file_not_in_analysis.assert_called_with(
                analysis, analyzed_file)
            self.assertEqual(
                result['analysis'][analyzed_file]['summary'].get(
                    'analysis_log'), analysis_output[analyzed_file])
