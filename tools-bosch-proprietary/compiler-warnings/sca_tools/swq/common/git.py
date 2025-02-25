# =============================================================================
#  C O P Y R I G H T
# -----------------------------------------------------------------------------
#  Copyright (c) 2023 by Robert Bosch GmbH. All rights reserved.
#
#  This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
#  distribution is an offensive act against international law and may be
#  prosecuted under federal law. Its content is company confidential.
# =============================================================================
#  Filename: git.py
# ----------------------------------------------------------------------------
"""Module contains Git commands invocation functions using Git Python library
"""

from swq.common.logger import LOGGER
from swq.common.return_codes import RC_GIT_COMMAND_ERROR

try:
    import git
except (ImportError, ModuleNotFoundError) as exception:
    git = None
    LOGGER.warning(exception)


def git_repo(path_to_repo):
    """This function is used in all git functions and it is needed for
    getting git repo object for executing different methods of python git
    module in different functions"""
    try:
        return git.Repo(path_to_repo, search_parent_directories=True)
    except git.InvalidGitRepositoryError:
        LOGGER.warning("Not a Git repository: %s", path_to_repo)

    return None


def merge_base(path_to_repo, target_hash):
    """Function invokes git merge-base command. Returns a string
    output and exit code of command execution"""
    return_code = 0
    command_output = ""

    repo = git_repo(path_to_repo)

    try:
        git_object = repo.git
        command_output = git_object.merge_base('HEAD', target_hash)
    except (git.GitError, AttributeError) as git_error:
        LOGGER.error("Git merge-base execution failed")
        LOGGER.error(git_error)
        return_code = RC_GIT_COMMAND_ERROR

    return command_output, return_code


def rev_parse(path_to_repo):
    """Function invokes git rev-parse command. Returns a string
    output and exit code of command execution"""
    return_code = 0
    command_output = ""

    repo = git_repo(path_to_repo)

    try:
        git_object = repo.git
        command_output = git_object.rev_parse('--verify', 'HEAD')
    except (git.GitError, AttributeError) as git_error:
        LOGGER.error("Git rev-parse execution failed")
        LOGGER.error(git_error)
        return_code = RC_GIT_COMMAND_ERROR

    return command_output, return_code


def git_diff(path_to_repo, commit_hash, **kwargs):
    """Function invokes git diff command. Returns a string
    output and exit code of command execution"""
    return_code = 0
    command_output = ""

    repo = git_repo(path_to_repo)

    try:
        git_object = repo.git
        command_output = git_object.diff(commit_hash,
                                         'HEAD',
                                         name_only=True,
                                         **kwargs)
    except (git.GitError, AttributeError) as git_error:
        LOGGER.error("Git diff execution failed")
        LOGGER.error(git_error)
        return_code = RC_GIT_COMMAND_ERROR

    return command_output, return_code


def git_diff_submodule(path_to_repo,
                       commit_hash,
                       submodule,
                       git_diff_filter="rd"):
    """Function invokes git diff command in submodule.
    Returns a string output and exit code of command execution"""
    return_code = 0
    command_output = ""

    repo = git_repo(path_to_repo)

    try:
        git_object = repo.git
        command_output = git_object.diff(commit_hash,
                                         'HEAD',
                                         submodule,
                                         name_only=True,
                                         diff_filter=git_diff_filter)
    except (git.GitError, AttributeError) as git_error:
        LOGGER.error("Git diff with submodule execution failed")
        LOGGER.error(git_error)
        return_code = RC_GIT_COMMAND_ERROR

    return command_output, return_code


def untracked_files(path_to_repo):
    """Function invokes git command to gather untracked files. Returns a list
    output and exit code of command execution"""
    return_code = 0
    command_output = ""

    repo = git_repo(path_to_repo)

    try:
        command_output = repo.untracked_files
    except (git.GitError, AttributeError) as git_error:
        LOGGER.error("Git untracked files execution failed")
        LOGGER.error(git_error)
        return_code = RC_GIT_COMMAND_ERROR

    return command_output, return_code


def remote_origin_url(path_to_repo):
    """Function runs git command to gather remote origin URL.
    Returns a list output and exit code of command execution"""
    return_code = 0
    command_output = ""

    repo = git_repo(path_to_repo)

    try:
        command_output = None
        remotes = repo.remotes
        if remotes:
            command_output = remotes.origin.url
    except (git.GitError, AttributeError) as git_error:
        LOGGER.error("Git remotes execution failed")
        LOGGER.error(git_error)
        return_code = RC_GIT_COMMAND_ERROR

    return command_output, return_code
