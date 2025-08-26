#!/usr/bin/python
# ************************************************************************
# *                                                                      *
# * COPYRIGHT RESERVED, Robert Bosch GmbH, 2023. All rights reserved.    *
# * The reproduction, distribution and utilization of this document as   *
# * well as the communication of its contents to others without explicit *
# * authorization is prohibited. Offenders will be held liable for the   *
# * payment of damages. All rights reserved in the event of the grant of *
# * a patent, utility model or design.                                   *
# *                                                                      *
# ************************************************************************

"""utilities Module

This module provides all the utility functions used
"""

import argparse
import base64
import typing

import requests
from azure_devops import AzureDevOps
from coverage_parser import CoverageParser
from exceptions import CoverageParseError
from globals import LOGGER, PROJECT_ROOT


def get_coverage_for_branch(args: argparse.Namespace, branch: str):
    """
    get coverage information for a specific branch

    :param: str: branch name
    :param: args: command line args

    :return:  ref_branch_decision_coverage, ref_branch_statement_coverage,
              ref_branch_decision_coverage_data, ref_branch_statement_coverage_data
    """

    LOGGER.info(120 * "-")
    LOGGER.info("-------->@get_coverage_for_branch")
    LOGGER.info("Getting code coverage report for branch: %s...", branch)

    try:
        # NOTE: Update the implementation if coverage for VRTEonLinux is
        # enabled in future
        coverage_artifact_name = (
            "_codecoverageReports_prp_class1_qnx_qemu_x86_VRTEonQNX"
        )
        az_devops = AzureDevOps()
        build_id = az_devops.get_build_id(branch=branch)
        artifact_info = az_devops.get_artifact_info(
            build_id=build_id, name=coverage_artifact_name
        )
        download_url = artifact_info["resource"]["downloadUrl"]
        artifact_file_url = download_url.replace(
            "format=zip", "format=file&subPath=%2FCoverageReport%2Findex.html"
        )

        authorization = az_devops.convert_to_base64(
            az_devops.get_access_token()
        )
        headers = {
            "Accept": "application/json",
            "Authorization": "Basic " + authorization,
        }
        response = requests.get(url=artifact_file_url, headers=headers)

        artifact_path_host = f"{PROJECT_ROOT}/_test/{branch}.html"
        with open(artifact_path_host, "w", encoding="utf-8") as file:
            file.write(response.text)

        coverage_parser = CoverageParser(
            filepath=artifact_path_host,
            threshold_decision_coverage=int(args.decisioncoverage),
            threshold_statement_coverage=int(args.statementcoverage),
        )
        coverage_parser.parse()
        ref_branch_decision_coverage = coverage_parser.get_decision_coverage()
        ref_branch_statement_coverage = coverage_parser.get_statement_coverage()

        LOGGER.info("Coverage details are read successfully for branch: %s", branch)
        LOGGER.info("Decision Coverage: %d", ref_branch_decision_coverage)
        LOGGER.info("Statement Coverage: %d", ref_branch_statement_coverage)
        return (
            ref_branch_decision_coverage,
            ref_branch_statement_coverage,
            coverage_parser.get_decision_coverage_data(),
            coverage_parser.get_statement_coverage_data(),
        )
    except Exception as exception:
        LOGGER.error(
            "Unable to get coverage report for branch: %s. Error: %s", branch, exception
        )
        raise exception


def get_coverage_report(args: argparse.Namespace):
    """
    prepare coverage report

    :param: args: command line args

    :return:  prepared coverage report with health status and result message
    """

    LOGGER.info(120 * "-")
    LOGGER.info("-------->@get_coverage_report")
    LOGGER.info("Getting code coverage report...")

    data = None
    decision_coverage = 0
    statement_coverage = 0
    coverage_dir = f"{PROJECT_ROOT}/_quality/CoverageReport"
    reference_branch = args.referencebranch

    try:
        (
            ref_branch_decision_coverage,
            ref_branch_statement_coverage,
            ref_branch_decision_coverage_data,
            ref_branch_statement_coverage_data,
        ) = get_coverage_for_branch(args=args, branch=reference_branch)
        coverage_parser = CoverageParser(
            filepath=f"{coverage_dir}/index.html",
            threshold_decision_coverage=int(args.decisioncoverage),
            threshold_statement_coverage=int(args.statementcoverage),
            ref_branch_decision_coverage=ref_branch_decision_coverage_data,
            ref_branch_statement_coverage=ref_branch_statement_coverage_data,
        )
        coverage_parser.parse()
        data = coverage_parser.get_coverage_data()
        decision_coverage = coverage_parser.get_decision_coverage()
        statement_coverage = coverage_parser.get_statement_coverage()
    except Exception as exception:
        LOGGER.error("Unable to parse the coverage report. Error: %s", exception)
        raise CoverageParseError from exception

    message = f"**Coverage: {decision_coverage}%/{statement_coverage}%\n\
        Coverage for {reference_branch}: {ref_branch_decision_coverage}%/\
            {ref_branch_statement_coverage}%\nCoverage metrics are not reached**"
    health = ":x:"
    comment_status = "active"
    coverage_check = (
        decision_coverage >= int(args.decisioncoverage)
        and statement_coverage >= int(args.statementcoverage)
        and decision_coverage >= ref_branch_decision_coverage
        and statement_coverage >= ref_branch_statement_coverage
    )
    if coverage_check:
        comment_status = "closed"
        health = ":heavy_check_mark:"
        message = f"**Coverage: {decision_coverage}%/{statement_coverage}%\n\
            Coverage for {reference_branch}: {ref_branch_decision_coverage}%/\
                {ref_branch_statement_coverage}%\nCoverage metrics are reached successfully**"

    report = {
        "comment": data,
        "health": health,
        "result": message,
        "comment_status": comment_status,
    }

    LOGGER.info("Coverage details are read successfully")
    return report


def get_comment(coverage_report: typing.Dict = None):
    """
    prepare the comment with coverage report

    :param: coverage_report: coverage report

    :return:  status of the PR comment and comment's content
    """

    message = """
## Code Coverage Report

<details>
  <summary><b>Detailed code coverage report</b></summary>
  {0}
</details>

Coverage Threshold Reached: {1}

{2}
    """.format(
        coverage_report["comment"], coverage_report["health"], coverage_report["result"]
    )

    return coverage_report["comment_status"], message


def get_json_body(status: str = None, content: str = None):
    """
    create json body for REST API

    :param: status: PR comment status
    :param: content: PR comment content

    :return:  status of the PR comment and comment's content
    """

    body = {
        "comments": [{"parentCommentId": 0, "content": content, "commentType": 1}],
        "status": status,
    }

    return body


def post_comment_to_pullrequest(args: argparse.Namespace):
    """
    Post comment to the pull request

    :param: args: command line args

    :return:  None
    """

    coverage_report = get_coverage_report(args=args)
    status, content = get_comment(coverage_report=coverage_report)
    json_data = get_json_body(status=status, content=content)
    az_devops = AzureDevOps()
    az_devops.post_comment(json_data=json_data)

    # Deleting Old PR comments is disabled
    # az_devops.delete_pr_comments(user_full_name=args.username)


def parse_arguments():
    """
    Parses the command line arguments.

    :param: None

    :return:  parsed arguments
    """

    arg_parser = argparse.ArgumentParser(description="StmMonitor")
    arg_parser.add_argument(
        "-dc",
        "--decisioncoverage",
        required=True,
        help="the threshold for decision coverage",
    )
    arg_parser.add_argument(
        "-sc",
        "--statementcoverage",
        required=True,
        help="the threshold for statement coverage",
    )
    arg_parser.add_argument(
        "-d",
        "--domain",
        required=True,
        help="domain and target",
    )
    arg_parser.add_argument(
        "-rb",
        "--referencebranch",
        help="name of the reference branch to compare the coverage",
        default="develop-vrte",
    )
    arg_parser.add_argument(
        "-u",
        "--username",
        help="full name of the author",
        default="Project Collection Build Service (bosch-denso-common)",
    )
    return arg_parser.parse_args()
