#!/usr/bin/python
"""Unittests for check_qaview.py script
"""
import os
import sys
import unittest
from csv import reader

import check_qaview

sys.path.append(os.path.join(os.path.split(__file__)[0], "..", ".."))


class TestCheckQaview(unittest.TestCase):
    def setUp(self):
        self.qaview_csv = os.path.join(
            os.path.split(__file__)[0], "testdata", "expected",
            "qacli-view.csv")

        for item in [self.qaview_csv]:
            assert os.path.exists(item), "%r does not exists!" % item

    def test_match_severity_level(self):
        self.assertIsNotNone(
            check_qaview.match_severity_level('13.0.2,severitylevel2'))

    def test_match_severity_level_none(self):
        self.assertIsNone(check_qaview.match_severity_level('severitylevels'))

    def test_get_severity_level(self):
        self.assertEqual(
            check_qaview.get_severity_level('13.0.2,severitylevel2'), 2)

    def test_count_number_of_issues(self):
        file_content = None
        with open(self.qaview_csv) as csv_file:
            file_content = csv_file.read()

        csv_from_output = reader(file_content.split('\n'),
                                 delimiter=',',
                                 quotechar='"')

        issues_dict = check_qaview.count_number_of_issues(csv_from_output)

        self.assertEqual(issues_dict.get("total_number_of_severitylevel9"), 0)
        self.assertEqual(issues_dict.get("total_number_of_severitylevel8"), 11)
        self.assertEqual(issues_dict.get("total_number_of_severitylevel7"), 0)
        self.assertEqual(issues_dict.get("total_number_of_severitylevel6"), 63)
        self.assertEqual(issues_dict.get("total_number_of_severitylevel5"), 2)
        self.assertEqual(issues_dict.get("total_number_of_severitylevel4"), 4)
        self.assertEqual(issues_dict.get("total_number_of_severitylevel3"), 0)
        self.assertEqual(issues_dict.get("total_number_of_severitylevel2"), 35)
        self.assertEqual(issues_dict.get("total_number_of_severitylevel1"), 0)
        self.assertEqual(issues_dict.get("total_number_of_severitylevel0"), 0)

    def test_list_of_open_issue_level(self):
        file_content = None
        with open(self.qaview_csv) as csv_file:
            file_content = csv_file.read()

        csv_from_output = reader(file_content.split('\n'),
                                 delimiter=',',
                                 quotechar='"')
        fail_dict = {'fail8': 0}
        issues_dict = check_qaview.count_number_of_issues(csv_from_output)
        open_issue_level = check_qaview.list_of_open_issue_level(
            issues_dict, fail_dict)
        self.assertEqual(open_issue_level, ['8'])


if __name__ == '__main__':
    unittest.main()
