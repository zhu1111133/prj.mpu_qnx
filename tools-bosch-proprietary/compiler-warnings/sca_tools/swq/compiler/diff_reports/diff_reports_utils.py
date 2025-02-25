# ============================================================================
#  C O P Y R I G H T
# -----------------------------------------------------------------------------
#  Copyright (c) 2023 by Robert Bosch GmbH. All rights reserved.
#
#  This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
#  distribution is an offensive act against international law and may be
#  prosecuted under federal law. Its content is company confidential.
# =============================================================================
#  Filename: diff_reports_utils.py
# ----------------------------------------------------------------------------
"""Module contains helper functions for diff_reports functionality"""

import os
import json
import typing
from collections import Counter
import jsonschema

from swq.common.logger import LOGGER
from swq.common.return_codes import RC_JSON_SCHEMA_VALIDATION_FAILED, \
    log_and_exit


def read_file_lines(filename: str) -> typing.List[str]:
    """ Reads file lines into list
    """
    with open(filename, 'r') as infile:
        data = infile.readlines()
    return data


def read_file(filename: str) -> str:
    """ Reads file content to string
    """
    with open(filename, 'r') as infile:
        data = infile.read()
    return data


def strip_drive(string: str) -> str:
    """Removes windows drive letter from path string
    """
    position: int = string.find(':\\')
    if position != -1:
        return string.rstrip()[position + 2:]
    return string


def validate_json(schema_file: str, data: dict) -> None:
    """Validates JSON data against provided schema file
    """
    with open(schema_file, 'r') as schf:
        schema = json.load(schf)

    try:
        jsonschema.validate(instance=data, schema=schema)
    except jsonschema.exceptions.ValidationError:
        LOGGER.error('Failed validation against schema with title "%s"',
                     schema['title'])

        log_and_exit(RC_JSON_SCHEMA_VALIDATION_FAILED)


def write_json_file(
        filename: str,
        data: typing.Union[dict, list],    # pylint: disable=E1136
        schema_file: str) -> None:
    """ Validates and writes data to JSON formatted file
    """
    validate_json(schema_file, data)
    with open(filename, 'w') as output_file:
        output_file.write(json.dumps(data))


def read_thresholds_file(tool: str, thresholds_file: str) -> typing.Counter:
    """Reads content of thresholds file for specified tool

      Arguments:
        tool: Name of the tool
        thresholds_file: Name of the thresholds file

      Raises:
        IOError
    """
    schema_file = f'{os.path.dirname(__file__)}/schemas/thresholds.json'
    thresholds: typing.Counter = Counter()
    with open(thresholds_file, 'r') as thf:
        data = json.load(thf)
        validate_json(schema_file, data)
        tool_thresholds = data[tool]
        for threshold in tool_thresholds:
            thresholds.update(
                {threshold['component_name']: threshold['threshold']})
    return thresholds


def get_changed_files(file_name: str) -> list:
    """Get files changed in PR from CHANGED_FILES_FILE provided by LUCx
    """
    with open(file_name, 'r') as changed_files_file:
        files_list = [
            strip_drive(os.path.normpath(line.strip()))
            for line in changed_files_file.readlines() if line.rstrip() != ''
        ]
        return files_list


def get_baseline_commit_id(commit_file_path: str) -> str:
    """ Get baseline commit id from file
    """
    baseline_commit_id = read_file_lines(commit_file_path)[0].strip()
    LOGGER.debug('Baseline commit id is %s', baseline_commit_id)
    return baseline_commit_id


def get_warnings(file_name: str) -> dict:
    """Reads compiler warnings from JSON formatted file
    """
    schema_file = os.path.join(os.path.dirname(__file__), 'schemas',
                               'compiler_warnings.json')
    with open(file_name, 'r') as wfile:
        warnings = json.load(wfile)
    validate_json(schema_file, warnings)
    return warnings
