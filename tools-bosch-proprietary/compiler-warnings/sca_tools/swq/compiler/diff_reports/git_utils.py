# ============================================================================
#  C O P Y R I G H T
# -----------------------------------------------------------------------------
#  Copyright (c) 2023 by Robert Bosch GmbH. All rights reserved.
#
#  This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
#  distribution is an offensive act against international law and may be
#  prosecuted under federal law. Its content is company confidential.
# =============================================================================
#  Filename: git_utils.py
# ----------------------------------------------------------------------------
"""Module contains Git commands invocation functions"""

import platform
import re
import subprocess
from typing import List, Tuple

from swq.common.logger import LOGGER


def git_cmd(command: str) -> subprocess.CompletedProcess:
    """ Execute git command with provided parameters as a subprocess
    """
    LOGGER.debug('running command: %s', command)
    if isinstance(command, str):
        cmd_output = subprocess.run(command.split(),
                                    check=False,
                                    capture_output=True,
                                    shell=(platform.system() == 'Windows'))
        return cmd_output
    raise TypeError('git_cmd param should be string')


def is_git_repo(path: str = '.') -> bool:
    """ Returns True is provided path is in git repo"""
    cmd = f'git -C {path} rev-parse'
    cmd_result = git_cmd(cmd)

    if cmd_result.returncode != 0:
        return False
    return True


def get_git_repo_root(path: str = '.') -> str:
    """ Returns base directory of current repo
    """
    if is_git_repo(path):
        cmd = 'git rev-parse --show-toplevel'
        cmd_result = git_cmd(cmd)
        return cmd_result.stdout.decode().strip()
    raise Exception('Not in git repo')


def get_file_content_from_ref(ref: str, file_path: str) -> str:
    """ Get file content from a specific git commit

        If file does not exist (for example baseline is created before file
        was added), then return an empty string.
    """
    # if not is_git_repo():
    #     LOGGER.warning('Not in git repository, skipping file content check')
    #     return ''

    cmd: str = f'git show {ref}:{file_path}'
    cmd_output = git_cmd(cmd)
    if cmd_output.returncode != 0:
        LOGGER.warning('Git command "%s" returned status %s, message was: %s',
                       cmd, cmd_output.returncode, cmd_output.stderr)
        LOGGER.warning(
            'Probably file %s appeared after baseline was created...',
            file_path)
        return ''
    return cmd_output.stdout.decode()


def get_git_renames(src_ref: str, dst_ref: str = '@') -> List[Tuple[str, ...]]:
    """ Extract history of renaming files from repository
        log and return it in the order from oldest to newest.
        Renames are tuples of (srcName, dstName).
    """
    result = []
    if not is_git_repo():
        LOGGER.warning('Not in git repository, skipping renamed files check')
        return result

    regex: str = r'^R\d+\s+([^\s]+)\s+([^\s]+)'
    cmd: str = f'git log --name-status {src_ref}..{dst_ref}'
    cmd_output = git_cmd(cmd)
    if cmd_output.returncode != 0:
        LOGGER.warning('Git command "%s" returned status %s, message was: %s',
                       cmd, cmd_output.returncode, cmd_output.stderr)
        LOGGER.warning(
            'Skipping search for renamed files. Results may be inaccurate...')
        return result
    matches = [
        re.search(regex, line)
        for line in cmd_output.stdout.decode().split("\n")
    ]

    for match in filter(None, matches):
        result.append(tuple(match.groups()))

    result.reverse()
    result.extend(get_git_status_renames())
    return result


def get_git_status_renames() -> List[Tuple[str, ...]]:
    """ Extract list of renamed files from git status.
        This function should be used
        when there are uncommitted changes in the repository. """
    result = []
    regex: str = r'^\s+renamed:\s+([^\s]+)\s+->\s+([^\s]+)'
    cmd: str = 'git status'
    cmd_output = git_cmd(cmd)
    if cmd_output.returncode != 0:
        LOGGER.warning('Git command "%s" returned status %s, message was: %s',
                       cmd, cmd_output.returncode, cmd_output.stderr)
        LOGGER.warning('Skipping search for current renamed files. '
                       'Results may be inaccurate...')
        return result
    matches = [
        re.search(regex, line)
        for line in cmd_output.stdout.decode().split("\n")
    ]

    for match in filter(None, matches):
        result.append(tuple(match.groups()))

    return result


def get_git_summary_renames(dst_ref: str) -> List[Tuple[str, ...]]:
    """ Get a list of renamed files between two commits from Git summary
    """
    result = []
    if not is_git_repo():
        LOGGER.warning('Not in git repository, skipping renamed files check')
        return result

    regex: str = r'rename\s+([^{]+)\s+=>\s+([^}\s]+)|(\S+){(\S+)\s+=>\s+(\S+)}'
    cmd: str = f'git diff --summary {dst_ref}'
    cmd_output = git_cmd(cmd)
    if cmd_output.returncode != 0:
        LOGGER.warning('Git command "%s" returned status %s, message was: %s',
                       cmd, cmd_output.returncode, cmd_output.stderr)
        LOGGER.warning(
            'Skipping search for renamed files. Results may be inaccurate...')
        return result
    matches = [
        re.search(regex, line)
        for line in cmd_output.stdout.decode().split("\n")
    ]
    renames = [
        tuple(filter(None, match.groups())) for match in matches
        if match is not None
    ]

    for rename in renames:
        if len(rename) == 2:
            result.append((rename[0], rename[1]))
        elif len(rename) == 3:
            result.append(
                (f'{rename[0]}{rename[1]}', f'{rename[0]}{rename[2]}'))
    return result
