#!/usr/bin/env python3
# ********************************************************************************************************************
# *                                                                                                                  *
# * COPYRIGHT RESERVED, ETAS GmbH, 2023. All rights reserved.                                                        *
# * The reproduction, distribution and utilization of this document as well as the communication of its contents to  *
# * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.   *
# * All rights reserved in the event of the grant of a patent, utility model or design.                              *
# *                                                                                                                  *
# ********************************************************************************************************************
"""
utilities Module

This module provides all the utility functions used
"""

import argparse
import json
import os
import pathlib
import time
import typing

import requests

from azure_devops import AzureDevOps
from coverage_parser import CoverageParser
from exceptions import CoverageParseError
from globals import (
    CODE_COVERAGE_FILE,
    CODE_COVERAGE_FOLDER,
    COMMENT_CHARACTER_LIMIT,
    COVERAGE_ARTIFACT_NAME,
    LOGGER,
    PROJECT_ROOT,
    SCA_ARTIFACT_NAME,
    SCA_READINESS_FILE,
    SCA_REPORT_FILE,
    SCA_STATUS_ARTIFACT_NAME,
    SCA_SUMMARY_FILE,
    coverage_file_path,
)
from sca_analysis import analyze_sca_report
from sca_parser import SCAParser


def get_coverage_for_branch(args: argparse.Namespace, branch: str):  # pylint: disable=too-many-locals
    """
    Get coverage information for a specific branch.s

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
        key = os.getenv("TEST_CODE_QUALITY_MONITOER", default="NOSET")
        artifact_path_host = f"{PROJECT_ROOT}/_test/{branch}.html"
        if key == "NOSET":
            az_devops = AzureDevOps()
            build_id = az_devops.get_build_id(branch=branch)
            artifact_info = az_devops.get_artifact_info(
                build_id=build_id, name=COVERAGE_ARTIFACT_NAME
            )
            download_url = artifact_info["resource"]["downloadUrl"]
            artifact_file_url = download_url.replace(
                "format=zip",
                "format=file&subPath=%2F"
                + CODE_COVERAGE_FOLDER
                + "%2F"
                + CODE_COVERAGE_FILE,
            )

            authorization = az_devops.convert_to_base64(az_devops.get_access_token())
            headers = {
                "Accept": "application/json",
                "Authorization": "Basic " + authorization,
            }
            response = requests.get(url=artifact_file_url, headers=headers)
            response.raise_for_status()

            coverage_fiile = response.text
            response.close()

        else:
            test_artifact = f"{PROJECT_ROOT}/_test/index_ref.html"
            with open(test_artifact, "r", encoding="utf-8") as artifact:
                coverage_fiile = artifact.read()

        with open(artifact_path_host, "w", encoding="utf-8") as file:
            file.write(coverage_fiile)

        coverage_parser = CoverageParser(
            filepath=pathlib.Path(artifact_path_host),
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
            True
        )
    except Exception as exception:
        LOGGER.error(
            "Unable to get coverage report for branch."
        )
        return (
            None,
            None,
            None,
            None,
            False
        )


def get_coverage_report(args: argparse.Namespace):  # pylint: disable=too-many-locals
    """
    Prepare coverage report.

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
    success=True

    (
        ref_branch_decision_coverage,
        ref_branch_statement_coverage,
        ref_branch_decision_coverage_data,
        ref_branch_statement_coverage_data,
        success
    ) = get_coverage_for_branch(args=args, branch=reference_branch)

    if success == True:
        coverage_parser = CoverageParser(
            filepath=pathlib.Path(coverage_file_path),
            threshold_decision_coverage=int(args.decisioncoverage),
            threshold_statement_coverage=int(args.statementcoverage),
            ref_branch_decision_coverage=ref_branch_decision_coverage_data,
            ref_branch_statement_coverage=ref_branch_statement_coverage_data,
        )
        coverage_parser.parse()
        data = coverage_parser.get_coverage_data()
        decision_coverage = coverage_parser.get_decision_coverage()
        statement_coverage = coverage_parser.get_statement_coverage()


        message = f"**Coverage: {decision_coverage}%/{statement_coverage}%\n\
            Coverage for {reference_branch}: {ref_branch_decision_coverage}%/\
                {ref_branch_statement_coverage}%\nCoverage metrics are not reached**"
        health = ":x:"
        comment_status = "active"
        coverage_check = (
            decision_coverage >= float(args.decisioncoverage)
            and statement_coverage >= float(args.statementcoverage)
            and decision_coverage >= ref_branch_decision_coverage
            and statement_coverage >= ref_branch_statement_coverage
        )
        if coverage_check:
            comment_status = "closed"
            health = ":heavy_check_mark:"
            message = f"""**Coverage: {decision_coverage}%/{statement_coverage}%\n\
                Coverage for {reference_branch}: {ref_branch_decision_coverage}%/\
                    {ref_branch_statement_coverage}%\nCoverage metrics are reached successfully**"""

        LOGGER.info("Coverage details are read successfully")
    else:
        LOGGER.error("Unable to parse the coverage report.")
        health="Not reached"
        message=f"""Failed to get coverage reports for branch: {reference_branch}"""
        comment_status="active"
        data=""
    
    return {
        "comment": data,
        "health": health,
        "result": message,
        "comment_status": comment_status,
        }


def get_sca_readiness(args: argparse.Namespace, branch: str, build_id: int = -1):  # pylint: disable=too-many-locals  # noqa: C901
    """
    Get sca status for a specific branch

    :param: args: command line args
    :param: str: branch name

    :return: Readiness status (True or False)
    """

    LOGGER.info(120 * "-")
    LOGGER.info("-------->@get_sca_readiness")
    LOGGER.info("Checking sca readiness for branch: %s...", branch)

    # Readiness values: 0 = Failure, 1 = success, -1 = exception
    sca_readiness = 0
    # Maximum waiting time for accessing SCA report
    counter_retry = int(int(args.waittimesca) / 10)

    # Fetch artifact from Azure and store the response as file locally for further processing

    # It is possible that docker containers for SCA extended and UT execution are running with different speeds.
    # This looping tries to provide a tolerance interval to detect published extended SCA report.
    # Retry is done only if artifact is not found.
    for count in range(counter_retry + 1):
        try:
            # NOTE: Update the implementation if sca for VRTEonLinux is
            # enabled in future
            key = os.getenv("TEST_CODE_QUALITY_MONITOER", default="NOSET")
            sca_status = ""
            if key == "NOSET":
                az_devops = AzureDevOps()
                if build_id == -1:
                    build_id = az_devops.get_build_id(branch=branch)
                LOGGER.info("Build ID for fetching SCA publishing status: %s", str(build_id))
                artifact_info = az_devops.get_artifact_info(
                    build_id=build_id, name=SCA_STATUS_ARTIFACT_NAME
                )
                download_url = artifact_info["resource"]["downloadUrl"]
                artifact_file_url = download_url.replace(
                    "format=zip", "format=file&subPath=%2F" + SCA_READINESS_FILE
                )

                authorization = az_devops.convert_to_base64(az_devops.get_access_token())
                headers = {
                    "Accept": "application/json",
                    "Authorization": "Basic " + authorization,
                }
                response = requests.get(url=artifact_file_url, headers=headers, timeout=10)
                response.raise_for_status()

                sca_status = response.text
                response.close()

            else:
                # refference branch
                if branch == "develop-vrte":
                    sca_extended_job_status = f"{PROJECT_ROOT}/_test/sca_extended_job_status_ref.txt"
                else:
                    sca_extended_job_status = f"{PROJECT_ROOT}/_test/sca_extended_job_status_target.txt"

                with open(sca_extended_job_status, "r", encoding="utf-8") as file:
                    sca_status = file.read()

            if "Succeeded" in sca_status:
                sca_readiness = 1
            else:
                sca_readiness = 0

            LOGGER.info("SCA status is read successfully for branch: %s", branch)

        except Exception:  # pylint: disable=broad-except
            LOGGER.warning(
                "Unable to get sca status for branch."
            )
            sca_readiness = -1

        if sca_readiness == 0:
            LOGGER.info(
                "SCA readiness result (failure) is available with delay: %ss.",
                str(count * 10)
            )
            break
        if sca_readiness == 1:
            LOGGER.info(
                "SCA readiness result (success) is available with delay: %ss.",
                str(count * 10)
            )
            break
        if sca_readiness == -1:
            LOGGER.info(
                "SCA artifact is not found. Downloading SCA report is retried with retry = %s.",
                str(count + 1)
            )
            # sleep for 10 seconds
            time.sleep(10)

    return sca_readiness == 1


def fetch_sca_report_for_branch(  # pylint: disable=too-many-arguments, too-many-locals
    args: argparse.Namespace,
    branch: str,
    artifact_path_host: str,
    artifact_name: str,
    report_file: str,
    build_id: int = -1,
):
    """
    fetch sca report for a specific branch

    :param: args: command line args
    :param: str: branch name
    :param: artifact_path_host: path to artifact on host
    :param: artifact_name: name of the azure artifact
    :param: report_file: name of the report file in artifact
    :param: build_id: build id

    :return: Download status of SCA report (True or False)
    """
    _ = args
    is_success = True

    LOGGER.info(120 * "-")
    LOGGER.info("-------->@get_sca_for_branch")
    LOGGER.info("Getting sca report for branch: %s...", branch)

    # fetch artifact from Azure and store the response as file locally for further processing
    try:
        # NOTE: Update the implementation if sca for VRTEonLinux is
        # enabled in future
        key = os.getenv("TEST_CODE_QUALITY_MONITOER", default="NOSET")
        sca_report = ""
        if key == "NOSET":
            az_devops = AzureDevOps()
            if build_id == -1:
                build_id = az_devops.get_build_id(branch=branch)
            LOGGER.info("Build ID for fetching SCA report: %s", str(build_id))
            artifact_info = az_devops.get_artifact_info(
                build_id=build_id, name=artifact_name
            )
            download_url = artifact_info["resource"]["downloadUrl"]
            artifact_file_url = download_url.replace(
                "format=zip", "format=file&subPath=%2F" + report_file
            )

            authorization = az_devops.convert_to_base64(az_devops.get_access_token())
            headers = {
                "Accept": "application/json",
                "Authorization": "Basic " + authorization,
            }
            response = requests.get(url=artifact_file_url, headers=headers, timeout=10)
            response.raise_for_status()

            sca_report = response.text
            response.close()

        else:
            if report_file == SCA_REPORT_FILE:
                sca_report_path = f"{PROJECT_ROOT}/_test/{report_file}"
            else:
                if branch == "develop-vrte":
                    sca_report_path = f"{PROJECT_ROOT}/_test/vrte_extended_astree_report_alarms-by-file_ref.html"
                else:
                    sca_report_path = f"{PROJECT_ROOT}/_test/vrte_extended_astree_report_alarms-by-file_target.html"

            with open(sca_report_path, "r", encoding="utf-8") as file:
                sca_report = file.read()

        with open(artifact_path_host, "w", encoding="utf-8") as file:
            file.write(sca_report)

        LOGGER.info("SCA report is fetched successfully for branch: %s", branch)

    except Exception:  # pylint: disable=broad-except
        LOGGER.warning(
            "Unable to fetch sca report for branch."
        )
        is_success = False

    return is_success


def get_sca_report(args: argparse.Namespace):  # pylint: disable=too-many-statements, too-many-locals
    """
    Prepare sca report.

    :param: args: command line args

    :return:  prepared sca report with health status and result message
    """

    LOGGER.info(120 * "-")
    LOGGER.info("-------->@get_sca_report")
    LOGGER.info("Getting sca report...")

    data: str = ""
    summary_info: str = ""
    count_unassessed: int = -1
    comment_status: str = "active"
    health: str = ":x:"
    message: str = ""
    reference_branch = args.referencebranch
    current_branch = os.environ["BUILD_SOURCEBRANCH"]
    current_build_id = int(os.environ["BUILD_BUILDID"])

    # refernce branch sca analysis
    sumamry_artifact_path_host = f"{PROJECT_ROOT}/_test/test_{SCA_SUMMARY_FILE}"
    if get_sca_readiness(
        args=args, branch=reference_branch
    ) and fetch_sca_report_for_branch(
        args=args,
        branch=reference_branch,
        artifact_path_host=sumamry_artifact_path_host,
        artifact_name=SCA_ARTIFACT_NAME,
        report_file=SCA_SUMMARY_FILE,
    ):
        ref_sca_parser = SCAParser(pathlib.Path(sumamry_artifact_path_host))
        ref_sca_parser.parse_summary_info()

        sumamry_artifact_path_host = f"{PROJECT_ROOT}/_test/{SCA_SUMMARY_FILE}"
        artifact_path_host = f"{PROJECT_ROOT}/_test/{SCA_REPORT_FILE}"
        if (
            get_sca_readiness(
                args=args, branch=current_branch, build_id=current_build_id
            )
            and fetch_sca_report_for_branch(
                args=args,
                branch=current_branch,
                artifact_path_host=sumamry_artifact_path_host,
                artifact_name=SCA_ARTIFACT_NAME,
                report_file=SCA_SUMMARY_FILE,
                build_id=current_build_id,
            )
            and fetch_sca_report_for_branch(
                args=args,
                branch=current_branch,
                artifact_path_host=artifact_path_host,
                artifact_name=SCA_ARTIFACT_NAME,
                report_file=SCA_REPORT_FILE,
                build_id=current_build_id,
            )
        ):
            data, count_unassessed = analyze_sca_report(PROJECT_ROOT, True)
            LOGGER.info("Unassessed warnings: %s", str(count_unassessed))

            sca_parser = SCAParser(
                filepath=pathlib.Path(sumamry_artifact_path_host),
                ref_exit_code=ref_sca_parser.get_exit_code(),
                ref_num_errors=ref_sca_parser.get_num_errors(),
                ref_num_rule_violations=ref_sca_parser.get_num_rule_violations(),
            )
            summary_info = sca_parser.parse_summary_info()

            summary_info += f"<br>**Errors for {reference_branch}: {ref_sca_parser.get_num_errors()}**<br>"
            summary_info += f"**Rule violations for {reference_branch}: {ref_sca_parser.get_num_rule_violations()}**<br>"

            is_exit_code_failed = sca_parser.get_exit_code().lower() != "success"
            is_new_rule_violations_introduced = (
                sca_parser.get_num_rule_violations()
                > ref_sca_parser.get_num_rule_violations()
            )
            is_erros_exist = sca_parser.get_num_errors() > 0
            summary_health_check_failed = (
                is_exit_code_failed
                or is_new_rule_violations_introduced
                or is_erros_exist
            )

            new_errors = sca_parser.get_num_errors() - ref_sca_parser.get_num_errors()
            new_rule_violations = (
                sca_parser.get_num_rule_violations()
                - ref_sca_parser.get_num_rule_violations()
            )

            if not summary_health_check_failed:
                health = ":heavy_check_mark:"
                comment_status = "closed"

            if not is_erros_exist:
                message += "**No errors are introduced.**<br>"
            elif new_errors > 0:
                message += f"**{new_errors} new errors are introduced.**<br>"

            if not is_new_rule_violations_introduced:
                message += "**No new rule violations are introduced.**<br>"
            else:
                message += (
                    f"**{new_rule_violations} new rule violations are introduced.**<br>"
                )

        if count_unassessed == -1:
            message += "<b>All SCA metrics are not available due to unavailable SCA report (failed SCA stage or timeout in fetching report).</b><br><br>"
        elif count_unassessed > 0:
            message += "<b>All SCA metrics are not reached due to unassessed warnings.</b><br><br>"
        else:
            comment_status = "closed"
            health = ":heavy_check_mark:"
            message += "<b>SCA metrics are reached successfully.</b><br><br>"

    total_comment: str = data + summary_info + health + message + comment_status
    if len(total_comment) > COMMENT_CHARACTER_LIMIT:
        data = ""
        LOGGER.warning(
            "Character limit exceeded for PR comment. Current data size: %s",
            len(total_comment),
        )

    LOGGER.info("SCA metrics are read successfully")
    return {
        "data": data,
        "summary": summary_info,
        "health": health,
        "result": message,
        "comment_status": comment_status,
    }


def get_coverage_comment(coverage_report: typing.Dict = None):
    """
    Prepare the comment with coverage report.

    :param: coverage_report: coverage report

    :return:  status of the PR comment and comment's content
    """

    if coverage_report is None:
        coverage_report = {}

    if len(coverage_report["comment"])>0:
        message = f"""
## Code Coverage Report

<details>
  <summary><b>Detailed code coverage report</b></summary>
  {coverage_report["comment"]}
</details>

Coverage Threshold Reached: {coverage_report["health"]}

{coverage_report["result"]}
    """
    else: 
        message = f"""
## Code Coverage Report

Coverage Threshold Reached: {coverage_report["health"]}

{coverage_report["result"]}
    """
    return coverage_report["comment_status"], message


def get_sca_comment(sca_report: typing.Dict[str, str] = None):
    """
    Prepare the comment with sca report.

    :param: sca_report: sca report

    :return:  status of the PR comment and comment's content
    """

    if sca_report is None:
        sca_report = {}

    detailed_sca_report: str = ""
    if len(sca_report["data"]) > 0:
        detailed_sca_report = f"""

<details>
  <summary><b>Detailed SCA report</b></summary>
  {sca_report["data"]}
</details>

        """

    message = f"""
## SCA Report
{detailed_sca_report}
{sca_report["summary"]}
{sca_report["result"]}

SCA metrics (No_Errors/No_New_Rule_Violations): {sca_report["health"]}

For more details, check the pipeline logs!
    """

    return sca_report["comment_status"], message


def get_json_body(status: str = None, content: str = None):
    """
    Create json body for REST API.

    :param: status: PR comment status
    :param: content: PR comment content

    :return:  status of the PR comment and comment's content
    """

    return {
        "comments": [{"parentCommentId": 0, "content": content, "commentType": 1}],
        "status": status,
    }


def post_comment_to_pullrequest(args: argparse.Namespace):
    """
    Post coverage report as a comment to the pull request.

    :param: args: command line args

    :return:  None
    """

    coverage_report = get_coverage_report(args=args)
    status, content = get_coverage_comment(coverage_report=coverage_report)
    json_data = get_json_body(status=status, content=content)
    key = os.getenv("TEST_CODE_QUALITY_MONITOER", default="NOSET")
    if key == "NOSET":
        az_devops = AzureDevOps()
        az_devops.post_comment(json_data=json_data)
        LOGGER.info("JSON DATA")
        LOGGER.info(json_data)
    else:
        with open("_test/result_codecoverage.json", "w", encoding="utf-8") as file:
            json.dump(json_data, file)


def post_comment_to_pullrequest_sca(args: argparse.Namespace):
    """
    Post sca report as a comment to the pull request.

    :param: args: command line args

    :return:  None
    """

    sca_report = get_sca_report(args=args)
    status, content = get_sca_comment(sca_report=sca_report)
    json_data = get_json_body(status=status, content=content)
    key = os.getenv("TEST_CODE_QUALITY_MONITOER", default="NOSET")
    if key == "NOSET":
        az_devops = AzureDevOps()
        az_devops.post_comment(json_data=json_data)
        LOGGER.info("JSON DATA")
        LOGGER.info(json_data)
    else:
        with open("_test/result_sca.json", "w", encoding="utf-8") as file:
            json.dump(json_data, file)


def parse_arguments():
    """
    Parse the command line arguments.

    :return:  parsed arguments
    """

    arg_parser = argparse.ArgumentParser(
        description="This script checks quality metrics"
    )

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
        "-sca",
        "--sca",
        action="store_true",
        help="post sca results as PR comment",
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
