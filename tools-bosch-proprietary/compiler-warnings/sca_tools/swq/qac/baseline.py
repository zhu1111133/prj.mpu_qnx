# =============================================================================
#  C O P Y R I G H T
# -----------------------------------------------------------------------------
#  Copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
#
#  This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
#  distribution is an offensive act against international law and may be
#  prosecuted under federal law. Its content is company confidential.
# =============================================================================
#  Filename: baseline.py
# ----------------------------------------------------------------------------
"""Defines methods to create/set qac baseline"""

from os import path as os_path

from swq.common.file.file_utils import move_file_to_target_folder, \
    check_if_hashshum_file_exists_and_validate as validate_baseline_file, \
    write_sha256_to_metadata
from swq.common.filesystem.filesystem_utils import copy_file
from swq.common.logger import LOGGER
from swq.qac import qac_commands
from swq.qac.constants import BASELINE_FILE_NAME
from swq.qac.file_transfer import retrieve_file_from_remote_resource
from swq.qac.qac_commands import create_baseline


def qac_create_baseline(config):
    """Creates baseline"""
    create_baseline(config)
    LOGGER.info("Moving baseline file to SCA Tools export directory")
    move_file_to_target_folder(config.local_baseline_cache_filepath,
                               config.target_baseline_filepath)
    write_sha256_to_metadata(config.target_baseline_filepath)


def set_baseline(config):
    """Sets baseline in case baseline file exists"""
    baseline_filepath = \
        os_path.join(config.target_baseline_folder, BASELINE_FILE_NAME)
    if os_path.exists(baseline_filepath):
        LOGGER.info('Baseline file exists. Setting up baseline in QAC project')
        qac_commands.setup_baseline(config, config.target_baseline_folder)


def retrieve_validate_baseline_file(config):
    """Retrieves and validates (if .sha file exists) baseline file"""
    if config.baseline_dirpath:
        LOGGER.info('Retrieving baseline file from %s',
                    config.get_parameter_name('LOCAL_BASELINE_PATH'))

        (baseline_directory, validation_required) = \
            retrieve_file_from_remote_resource(
                config.baseline_dirpath,
                config.target_baseline_folder,
                BASELINE_FILE_NAME)

        if validation_required:
            validate_baseline_file(
                os_path.join(baseline_directory, BASELINE_FILE_NAME))

        if baseline_directory == config.baseline_dirpath:
            source_baseline_filepath = os_path.join(config.baseline_dirpath,
                                                    BASELINE_FILE_NAME)
            target_baseline_filepath = os_path.join(
                config.target_baseline_folder, BASELINE_FILE_NAME)

            copy_file(source_baseline_filepath, target_baseline_filepath)
