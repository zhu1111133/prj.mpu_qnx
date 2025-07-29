"""
   Copyright (C) 2025 Robert Bosch GmbH.
   The reproduction, distribution and utilization of this file
   as well as the communication of its contents to others without
   express authorization is prohibited. Offenders will be held
   liable for the payment of damages. All rights reserved in the
   event of the grant of a patent, utility model or design.
"""

"""Utility functions for sphinx conf.py configuration files."""

import datetime
import glob
import re
import subprocess
from pathlib import Path
from typing import Any, Dict, List


def version_from_project_toml() -> str:
    """Get the version number from project.toml file."""
    return "0.0.1"
    # with Path("pyproject.toml").open() as toml:
    #     text = toml.read()
    #     matches = re.findall(r"^version = ['\"](\d+\.\d+\.\d+)['\"]", text, flags=re.MULTILINE)
    #     return matches[0]


def multi_glob(*glob_patterns: str) -> List[str]:
    """Expand the glob_patterns to a list of matching files/directories.

    :return: A list of matching files/directories.
    :rtype: List[str]
    """
    result = []
    for p in glob_patterns:
        for path in glob.glob(p):
            result.append(path)
    return result


def last_updated_from_git() -> str:
    """Get the last updated string from git command.

    :return: The last updated string in the format "$COMMIT_TIMESTAMP, $COMMIT_SHORTHASH" or if no commit was found
             "$CURRENT_TIMESTAMP, <no git commit available>"
    :rtype: str
    """
    timestamp_cmd = ["git", "log", "--pretty=format:'%ad'", "--date=local", "-n1"]
    shorthash_cmd = ["git", "log", "--pretty=format:'%h'", "--date=local", "-n1"]

    try:
        timestamp = subprocess.check_output(timestamp_cmd).decode("utf-8")  # noqa: S603
        shorthash = subprocess.check_output(shorthash_cmd).decode("utf-8")  # noqa: S603
        return f"{timestamp}, {shorthash}"
    except subprocess.CalledProcessError:
        return f"{datetime.datetime.now()}, <no git commit available>"


def git_config(setting: str) -> str:
    """Get a git config setting.

    :param setting: The setting to get, e.g. user.name or user.email
    :return: the value
    """
    config_cmd = ["git", "config", setting]
    try:
        value = subprocess.check_output(config_cmd).decode("utf-8")  # noqa: S603
        return value.strip()
    except subprocess.CalledProcessError:
        return "unknown"


def _copier_template_answers() -> Dict[str, Any]:
    """Read in a copier answers file.

    Note that we do not use another parser here because we don't want to take an extra dependency for that.

    :param answers_file: the copier answers file. Only key value pairs are supported - no nested stuff.
    """
    answers_file = Path(__file__).parent / "../../.copier-answers.yml"
    answers = {}
    with answers_file.open(encoding="utf-8") as file:
        while raw_line := file.readline():
            line = raw_line.strip()
            if line.startswith("#") or not line:
                continue
            key, value = line.split(": ")
            answers[key] = value
    return answers


# COPIER_TEMPLATE_ANSWERS = _copier_template_answers()
