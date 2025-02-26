# =============================================================================
#  C O P Y R I G H T
# -----------------------------------------------------------------------------
#  Copyright (c) 2020 by Robert Bosch GmbH. All rights reserved.
#
#  This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
#  distribution is an offensive act against international law and may be
#  prosecuted under federal law. Its content is company confidential.
# =============================================================================
# Filename: 	fix_ninja_json.py
# Author(s): 	Andre Silva (CC-AD/ESW4)
# ----------------------------------------------------------------------------
"""Fixes json file that contain special characters"""

import json

from common.config.config_parser_utils import open_t
from common.logger import LOGGER


def fix_ninja_json_entrypoint(config):
    """ Entrypoint method for fix_ninja_json functionality """
    input_file = config.input_ninja_json
    LOGGER.info("input_ninja_json: %s", str(input_file))

    modified_buildlog = input_file + ".fixed.json"

    modified_json = []
    with open_t(input_file) as input_ninja_json_file:
        data = json.load(input_ninja_json_file, strict=False)
        LOGGER.info("Original JSON length: " + str(len(data)))
        for item in data:

            fixed_command = item['command'].replace('@<<', '').replace(
                '<<', '').replace('\n', '').replace('\r', '')

            fixed_item = {
                "directory": item['directory'],
                "command": fixed_command,
                "file": item['file']
            }

            modified_json.append(fixed_item)

    LOGGER.info("Fixed JSON length: " + str(len(modified_json)))
    with open_t(modified_buildlog,
                mode="wt") as output_corrected_ninja_json_file:
        json.dump(modified_json,
                  output_corrected_ninja_json_file,
                  sort_keys=True,
                  indent=4,
                  ensure_ascii=False)

    LOGGER.info("- done -")
