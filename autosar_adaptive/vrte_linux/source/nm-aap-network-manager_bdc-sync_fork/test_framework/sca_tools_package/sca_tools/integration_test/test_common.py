# =============================================================================
#  C O P Y R I G H T
# -----------------------------------------------------------------------------
#  Copyright (c) 2020 by Robert Bosch GmbH. All rights reserved.
#
#  This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
#  distribution is an offensive act against international law and may be
#  prosecuted under federal law. Its content is company confidential.
# =============================================================================
# Filename:     test_common.py
# Author(s):     Claudia Chehade (CC-AD/ESW4)
# ----------------------------------------------------------------------------
"""Helps creating configs for tests"""

import os
import re
from itertools import zip_longest
import xlrd
import sca_tools

from common.logger import LOGGER
import qac.qac as qac
import qac.args_qac as qac_args
import qac.config_qac_parser as config_qac_parser
from qac.fix_ninja_json import fix_ninja_json_entrypoint
from find_includes import config_find_includes_parser

from qac.qac import qac_create, qac_analyze, qac_report, \
    qac_qavupload, qac_gui, qac_s101gen, qac_state, \
    qac_state_no_metrics, qac_qaview, qac_export_state
from find_includes.find_includes import find_includes_entrypoint
from coverity.coverity import coverity_create, \
    coverity_show_build_log_metrics, coverity_analyze, \
    coverity_export, coverity_preview_report, coverity_upload, \
    coverity_webapi_export

QAC_BIN_PATH = 'C:/TCC/Tools/helix_qac/2019.2_WIN64/common/bin'
DATE_SEARCH_PATTERN = r'\d{2}\/\d{2}\/\d{4} \d{1,2}:\d{1,2}:\d{1,2}'

MOCK_ENTRYPOINTS = {
    'find_includes': find_includes_entrypoint,
    'qac_create': qac_create,
    'qac_analyze': qac_analyze,
    'qac_report': qac_report,
    'qac_qavupload': qac_qavupload,
    'qac_gui': qac_gui,
    'qac_s101gen': qac_s101gen,
    'qac_state': qac_state,
    'qac_state_no_metrics': qac_state_no_metrics,
    'qac_qaview': qac_qaview,
    'qac_export_state': qac_export_state,
    'qac_fix_ninja_json': fix_ninja_json_entrypoint,
    'coverity_create': coverity_create,
    'coverity_check_buildlog': coverity_show_build_log_metrics,
    'coverity_analyze': coverity_analyze,
    'coverity_export': coverity_export,
    'coverity_preview_report': coverity_preview_report,
    'coverity_upload': coverity_upload,
    'coverity_webapi_export': coverity_webapi_export
}


def get_prqa_helper_filepath(dirpath, json_file_name):
    return os.path.join(dirpath, "integration_test", "testdata", "json",
                        json_file_name)


def get_config(dirpath, json_file_name, helix_path, helper_target):

    prqa_helper_filepath = prqa_helper_filepath = os.path.join(
        dirpath, "integration_test", "testdata", "json", json_file_name)
    project_root = os.path.join(dirpath, "..")
    LOGGER.info('project_root %s', project_root)

    LOGGER.info('JSON path is %s', prqa_helper_filepath)
    args = [
        'qac', helper_target, '--datastore_path', prqa_helper_filepath,
        '--qac_bin_path', helix_path, '--project_root', project_root,
        '--datastore_target', 'test_1_5'
    ]

    parsed_args = sca_tools._parse_arguments(MOCK_ENTRYPOINTS, args)

    return config_qac_parser.parse_configuration_dicts(prqa_helper_filepath,
                                                       vars(parsed_args))


def get_find_includes_config(dirpath, json_file_name):

    prqa_helper_filepath = prqa_helper_filepath = os.path.join(
        dirpath, "test", "testdata", "json", json_file_name)

    LOGGER.info('JSON path is %s', prqa_helper_filepath)
    args = [
        '--datastore_path', prqa_helper_filepath, 'find_includes',
        '--datastore_target', 'test_1_5'
    ]

    parsed_args = sca_tools._parse_arguments(MOCK_ENTRYPOINTS, args)
    return config_find_includes_parser.parse_configuration_dicts(
        vars(parsed_args))


def print_file(file_name):
    if os.path.exists(file_name):
        with open(file_name) as file:
            for line in file:
                LOGGER.info(line.rstrip('\n'))

    else:
        LOGGER.error('file NOT found', file_name)


def get_content(file_name):
    LOGGER.info('Get content of %s', file_name)
    content = ''
    if file_name is None:
        return content
    if os.path.exists(file_name):
        with open(file_name) as file:
            for line in file:
                content = content + line.rstrip('\n').strip()
    return content


def compare_files_by_pattern(path1, path2, filename_pattern):

    file1 = find_file(path1, filename_pattern)
    LOGGER.info("Searching file1 {}".format(file1))
    if file1 is None:
        LOGGER.error("File not found {}".format(file1))
        return False
    print('-------------------------------------', filename_pattern)
    file2 = find_file(path2, filename_pattern)
    LOGGER.info("Searching file2 {}".format(file2))
    if file2 is None:
        LOGGER.error("File not found {}".format(file2))
        return False
    return True


def find_file(path, filename_pattern):
    for filename in os.listdir(path):
        if filename.startswith(filename_pattern):
            LOGGER.info("file found: {} in: {}".format(filename, path))
            return os.path.join(path, filename)
    LOGGER.error("file NOT found: {} in: {}".format(filename_pattern, path))
    return None


def remove_ignore_pattern(content, IGNORE_PATTERN=None):
    '''removes timestamp following pattern like 25/03/2020 12:44:23'''
    matches = re.findall(DATE_SEARCH_PATTERN, content)
    for match in matches:
        content = content.replace(match, '')

    if IGNORE_PATTERN == '' or IGNORE_PATTERN is None:
        return content

    content = re.sub(IGNORE_PATTERN, '', content, 5, re.MULTILINE)

    return content


def compare_files(file1, file2, IGNORE_PATTERN=''):
    # LOGGER.info('Compare %s', file1)
    # LOGGER.info('.... to %s ', file2)
    c1 = remove_ignore_pattern(get_content(file1), IGNORE_PATTERN)
    c2 = remove_ignore_pattern(get_content(file2), IGNORE_PATTERN)
    if c1 == c2:
        LOGGER.info("Files are equal %s %s", file1, file2)
        return True
    else:
        LOGGER.error('FILEs are different file1 {} file2 {}'.format(
            file1, file2))
        return False


def compare_xlsx_files(file1, file2, IGNORE_PATTERN=''):
    rb1 = xlrd.open_workbook(file1)
    rb2 = xlrd.open_workbook(file2)

    sheet1 = rb1.sheet_by_index(0)
    sheet2 = rb2.sheet_by_index(0)
    LOGGER.info('Compare FILEs here file1 {} file2 {}'.format(file1, file2))

    # ignore sheet info
    compare = False

    for rownum in range(max(sheet1.nrows, sheet2.nrows)):
        if rownum < sheet1.nrows:
            row_rb1 = sheet1.row_values(rownum)
            row_rb2 = sheet2.row_values(rownum)

            if not compare:
                continue

            for colnum, (c1, c2) in enumerate(zip_longest(row_rb1, row_rb2)):
                if c1.startswith('"SHEET summary"'):
                    compare = True
                if remove_ignore_pattern(str(c1)) != remove_ignore_pattern(
                        str(c2)):
                    LOGGER.info("Row {} Col {} -> {} != {}".format(
                        rownum + 1, colnum + 1, c1, c2))
                    return False
        else:
            LOGGER.error("Row {} missing".format(rownum + 1))
            return False
    return True
