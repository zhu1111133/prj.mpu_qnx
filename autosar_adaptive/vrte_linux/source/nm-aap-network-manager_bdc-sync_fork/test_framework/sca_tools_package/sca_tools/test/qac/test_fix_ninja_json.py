# =============================================================================
#  C O P Y R I G H T
# -----------------------------------------------------------------------------
#  Copyright (c) 2020 by Robert Bosch GmbH. All rights reserved.
#
#  This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
#  distribution is an offensive act against international law and may be
#  prosecuted under federal law. Its content is company confidential.
# =============================================================================
# Filename: 	test_fix_ninja_json.py
# Author(s): 	Andre Silva (CC-AD/ESW4)
# ----------------------------------------------------------------------------
""" Tests for qac/fix_ninja_json.py """

import json

from unittest import TestCase, mock
from unittest.mock import patch
from qac import fix_ninja_json


class TestFixJinjaJson(TestCase):
    """ TestFixJinjaJson class """
    def setUp(self):
        self.config = mock.Mock(input_ninja_json=None)

    def test_fix_ninja_json_entrypoint(self):
        """ Test fix_ninja_json_entrypoint """

        self.config.input_ninja_json = 'foo.json'
        modified_file = self.config.input_ninja_json + '.fixed.json'
        json_data = '[{\
"directory": "foo/bar",\
"command": "gcc -o fileA.c.obj -c fileA.c",\
"file": "fileA.c"\
}]'

        with patch('qac.fix_ninja_json.LOGGER'), \
                patch('common.config.config_parser_utils.open',
                      new_callable=mock.mock_open,
                      read_data=json_data) \
                as mocked_open, \
                patch('json.dump') as mocked_json_dump:

            handlers = (
                mocked_open.return_value,
                mock.mock_open(read_data=json_data).return_value,
            )
            mocked_open.side_effect = handlers

            fix_ninja_json.fix_ninja_json_entrypoint(self.config)
            mocked_open.assert_called_with(modified_file,
                                           mode='wt',
                                           buffering=mock.ANY,
                                           encoding='utf-8',
                                           errors=mock.ANY,
                                           newline=mock.ANY,
                                           closefd=mock.ANY,
                                           opener=mock.ANY)
            mocked_json_dump.assert_called_with(json.loads(json_data),
                                                handlers[1],
                                                ensure_ascii=False,
                                                indent=4,
                                                sort_keys=True)
            mocked_open.reset_mock()
            mocked_json_dump.reset_mock()

        json_data = '[{\
"directory": "foo/bar",\
"command": "gcc -o fileA.c.obj -c fileA.c @<< \r\n <<",\
"file": "fileA.c"\
}]'

        expected_json_data = '[{\
"directory": "foo/bar",\
"command": "gcc -o fileA.c.obj -c fileA.c   ",\
"file": "fileA.c"\
}]'

        with patch('qac.fix_ninja_json.LOGGER'), \
                patch('common.config.config_parser_utils.open',
                      new_callable=mock.mock_open,
                      read_data=json_data) \
                as mocked_open, \
                patch('json.dump') as mocked_json_dump:

            handlers = (
                mocked_open.return_value,
                mock.mock_open(read_data=expected_json_data).return_value,
            )
            mocked_open.side_effect = handlers

            fix_ninja_json.fix_ninja_json_entrypoint(self.config)
            mocked_open.assert_called_with(modified_file,
                                           mode='wt',
                                           buffering=mock.ANY,
                                           encoding='utf-8',
                                           errors=mock.ANY,
                                           newline=mock.ANY,
                                           closefd=mock.ANY,
                                           opener=mock.ANY)
            mocked_json_dump.assert_called_with(json.loads(expected_json_data),
                                                handlers[1],
                                                ensure_ascii=False,
                                                indent=4,
                                                sort_keys=True)
