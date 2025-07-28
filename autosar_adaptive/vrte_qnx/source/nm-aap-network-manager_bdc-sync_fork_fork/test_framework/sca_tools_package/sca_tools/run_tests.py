# =============================================================================
#  C O P Y R I G H T
# -----------------------------------------------------------------------------
#  Copyright (c) 2020 by Robert Bosch GmbH. All rights reserved.
#
#  This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
#  distribution is an offensive act against international law and may be
#  prosecuted under federal law. Its content is company confidential.
# =============================================================================
# Filename: 	run_tests.py
# Author(s): 	Andre Silva (CC-AD/ESW4)
# ----------------------------------------------------------------------------

import argparse
import unittest
import xmlrunner
import integration_test.all_tests
import test.qac.all_tests


def run_tests(output_directory, generate_reports):
    testSuite = integration_test.all_tests.create_test_suite()
    testSute_unit = test.qac.all_tests.create_test_suite()
    if not generate_reports:
        unittest.TextTestRunner().run(testSuite)
        unittest.TextTestRunner().run(testSute_unit)
    else:
        xmlrunner.XMLTestRunner(output=output_directory).run(testSuite)
        xmlrunner.XMLTestRunner(output=output_directory).run(testSute_unit)


def create_argument_parser():

    parser = argparse.ArgumentParser(
        description='Test runner for SCA Tools Package.')

    parser.add_argument(
        '-o',
        '--output_directory',
        default='test_results',
        help='Directory to save test reports')

    parser.add_argument(
        '-gr',
        '--generate_reports',
        default=False,
        help='Generage XML reports')
    
    return parser


parser = create_argument_parser()
parsed_args = parser.parse_args()

run_tests(parsed_args.output_directory, parsed_args.generate_reports)