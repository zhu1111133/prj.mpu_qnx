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
import csv
import time

import requests
from azure_devops import AzureDevOps
from coverage_parser import CoverageParser
from exceptions import CoverageParseError
from globals import LOGGER, PROJECT_ROOT, coverage_artifact_name, sca_artifact_name, sca_status_artifact_name, \
    code_coverage_folder, code_coverage_file, coverage_file_path, sca_readiness_file, sca_report_file
from sca_analysis import analyze_sca_report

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
        az_devops = AzureDevOps()
        build_id = az_devops.get_build_id(branch=branch)
        LOGGER.info("Build ID for fetching coverage report: " + str(build_id))
        artifact_info = az_devops.get_artifact_info(
            build_id=build_id, name=coverage_artifact_name
        )
        download_url = artifact_info["resource"]["downloadUrl"]
        artifact_file_url = download_url.replace(
            "format=zip", "format=file&subPath=%2F" + code_coverage_folder + "%2F" + code_coverage_file
        )

        authorization = az_devops.convert_to_base64(
            az_devops.get_access_token()
        )
        headers = {
            "Accept": "application/json",
            "Authorization": "Basic " + authorization,
        }
        response = requests.get(url=artifact_file_url, headers=headers, timeout=10)
        # Raise exception if response is not valid. (for status code: non-200)
        response.raise_for_status()

        artifact_path_host = f"{PROJECT_ROOT}/_test/{branch}.html"
        with open(artifact_path_host, "w", encoding="utf-8") as file:
            file.write(response.text)

        response.close()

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
        LOGGER.error("Unable to get coverage report for branch: %s. Error: %s", branch, exception)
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
    reference_branch = args.referencebranch

    try:
        (
            ref_branch_decision_coverage,
            ref_branch_statement_coverage,
            ref_branch_decision_coverage_data,
            ref_branch_statement_coverage_data,
        ) = get_coverage_for_branch(args=args, branch=reference_branch)
        coverage_parser = CoverageParser(
            filepath=coverage_file_path,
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
        LOGGER.warning("Unable to parse the coverage report. Error: %s", exception)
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


def get_sca_readiness(args: argparse.Namespace, branch: str) -> bool:
    """
    get sca status for a specific branch

    :param: args: command line args
    :param: str: branch name

    :return: Readiness status (True or False)
    """

    LOGGER.info(120 * "-")
    LOGGER.info("-------->@get_sca_readiness_for_branch")
    LOGGER.info("Checking sca readiness for branch: %s...", branch)

    # Readiness values: 0 = Failure, 1 = success, -1 = exception
    sca_readiness = 0
    # Maximum waiting time for accessing SCA report
    counterRetry = int(int(args.waittimesca) / 10)

    # Fetch artifact from Azure and store the response as file locally for further processing
    
    # It is possible that docker containers for SCA extended and UT execution are running with different speeds.
    # This looping tries to provide a tolerance interval to detect published extended SCA report.
    # Retry is done only if artifact is not found.
    for count in range(counterRetry+1):
        try:
            # NOTE: Update the implementation if sca for VRTEonLinux is
            # enabled in future
            az_devops = AzureDevOps()
            LOGGER.info("Build ID for fetching SCA publishing status: " + str(args.buildid))
            artifact_info = az_devops.get_artifact_info(
                build_id=args.buildid, name=sca_status_artifact_name
            )
            download_url = artifact_info["resource"]["downloadUrl"]
            artifact_file_url = download_url.replace(
                "format=zip", "format=file&subPath=%2F" + sca_readiness_file
            )

            authorization = az_devops.convert_to_base64(
                az_devops.get_access_token()
            )
            headers = {
                "Accept": "application/json",
                "Authorization": "Basic " + authorization,
            }
            response = requests.get(url=artifact_file_url, headers=headers, timeout=10)
            response.raise_for_status()

            if "Succeeded" in response.text:
                sca_readiness = 1
            else:
                sca_readiness = 0

            response.close()

            LOGGER.info("SCA status is read successfully for branch: %s", branch)

        except Exception as exception:
            LOGGER.warning(
                "Unable to get sca status for branch: %s.", branch
            )
            sca_readiness = -1

        if sca_readiness == 0:
            LOGGER.info("SCA readiness result (failure) is available with delay: " + str(count*10) + "s.")
            break
        elif sca_readiness == 1:
            LOGGER.info("SCA readiness result (success) is available with delay: " + str(count*10) + "s.")
            break
        elif sca_readiness == -1:
            LOGGER.info("SCA artifact is not found. Downloading SCA report is retried with retry = " + \
                str(count+1) + ".")
            # sleep for 10 seconds
            time.sleep(10)

    return (sca_readiness == 1)


def fetch_sca_report_for_branch(args: argparse.Namespace, branch: str) -> bool:
    """
    fetch sca report for a specific branch

    :param: args: command line args
    :param: str: branch name

    :return: Download status of SCA report (True or False)
    """

    isSuccess = True

    LOGGER.info(120 * "-")
    LOGGER.info("-------->@get_sca_for_branch")
    LOGGER.info("Getting sca report for branch: %s...", branch)

    # fetch artifact from Azure and store the response as file locally for further processing
    try:
        # NOTE: Update the implementation if sca for VRTEonLinux is
        # enabled in future
        az_devops = AzureDevOps()
        LOGGER.info("Build ID for fetching SCA report: " + str(args.buildid))
        artifact_info = az_devops.get_artifact_info(
            build_id=args.buildid, name=sca_artifact_name
        )
        download_url = artifact_info["resource"]["downloadUrl"]
        artifact_file_url = download_url.replace(
            "format=zip", "format=file&subPath=%2F" + sca_report_file
        )

        authorization = az_devops.convert_to_base64(
            az_devops.get_access_token()
        )
        headers = {
            "Accept": "application/json",
            "Authorization": "Basic " + authorization,
        }
        response = requests.get(url=artifact_file_url, headers=headers, timeout=10)
        response.raise_for_status()

        artifact_path_host = f"{PROJECT_ROOT}/_test/" + sca_report_file
        with open(artifact_path_host, "w", encoding="utf-8") as file:
            file.write(response.text)

        response.close()

        LOGGER.info("SCA report is fetched successfully for branch: %s", branch)

    except Exception as exception:
        LOGGER.warning(
            "Unable to fetch sca report for branch: %s.", branch
        )
        isSuccess = False

    return isSuccess

def get_sca_report(args: argparse.Namespace):
    """
    prepare sca report

    :param: args: command line args

    :return:  prepared sca report with health status and result message
    """

    LOGGER.info(120 * "-")
    LOGGER.info("-------->@get_sca_report")
    LOGGER.info("Getting sca report...")

    data = ''
    countUnassessed=-1
    
    if get_sca_readiness(args=args, branch=args.branch) and fetch_sca_report_for_branch(args=args, branch=args.branch):
        data, countUnassessed = analyze_sca_report(PROJECT_ROOT, True)
        LOGGER.info("Unassessed warnings: " + str(countUnassessed)) 

    if countUnassessed == -1:
        comment_status = "active"
        health = ":x:"
        message = f"**SCA metrics are not available due to unavailable SCA report (failed SCA stage or timeout in fetching report).**"
    elif countUnassessed > 0:
        comment_status = "active"
        health = ":x:"
        message = f"**SCA metrics are not reached due to unassessed warnings.**"
    else:
        comment_status = "closed"
        health = ":heavy_check_mark:"
        message = f"**SCA metrics are reached successfully**"

    report = {
        "comment": data,
        "health": health,
        "result": message,
        "comment_status": comment_status,
    }

    LOGGER.info("SCA metrics are read successfully")
    return report


def get_comment_sca(sca_report: typing.Dict = None):
    """
    prepare the comment with sca report

    :param: sca_report: sca report

    :return:  status of the PR comment and comment's content
    """

    message = """
## SCA Report

<details>
  <summary><b>Detailed SCA report</b></summary>
  {0}
</details>

SCA metrics: {1}

{2}
    """.format(
        sca_report["comment"], sca_report["health"], sca_report["result"]
    )

    return sca_report["comment_status"], message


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


def post_comment_to_pullrequest_code_coverage(args: argparse.Namespace):
    """
    Post comment to the pull request

    :param: args: command line args

    :return:  None
    """

    coverage_report = get_coverage_report(args=args)
    if coverage_report:
        status, content = get_comment(coverage_report=coverage_report)
        json_data = get_json_body(status=status, content=content)
        az_devops = AzureDevOps()
        az_devops.post_comment(json_data=json_data)

    # Deleting Old PR comments is disabled
    # az_devops.delete_pr_comments(user_full_name=args.username)


def post_comment_to_pullrequest_sca(args: argparse.Namespace):
    """
    Post comment to the pull request

    :param: args: command line args

    :return:  None
    """
    az_devops = AzureDevOps()

    sca_report = get_sca_report(args=args)
    status, content = get_comment_sca(sca_report=sca_report)
    json_data = get_json_body(status=status, content=content)
    az_devops.post_comment(json_data=json_data)

    # Deleting Old PR comments is disabled
    # az_devops.delete_pr_comments(user_full_name=args.username)


def parse_arguments():
    """
    Parses the command line arguments.

    :param: None

    :return:  parsed arguments
    """

    arg_parser = argparse.ArgumentParser(description="saf_process_check")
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
        "-i",
        "--buildid",
        required=True,
        help="buildid",
    )
    arg_parser.add_argument(
        "-b",
        "--branch",
        required=True,
        help="current branch",
    )
    arg_parser.add_argument(
        "-rb",
        "--referencebranch",
        help="name of the reference branch to compare the coverage",
        default="develop-vrte",
    )
    arg_parser.add_argument(
        "-w",
        "--waittimesca",
        help="maximum waiting time for fetching extended sca report",
        default="300",
    )
    arg_parser.add_argument(
        "-u",
        "--username",
        help="full name of the author",
        default="Project Collection Build Service (bosch-denso-common)",
    )
    return arg_parser.parse_args()
