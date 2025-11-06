"""
   Copyright (C) 2025 Robert Bosch GmbH.
   The reproduction, distribution and utilization of this file as well
   as the communication of its contents to others without express
   authorization is prohibited. Offenders will be held liable for the
   payment of damages. All rights reserved in the event of the grant of
   a patent, utility model or design.
"""

"""utility functions to parse quality diff check reports and to manage related jira tickets."""

# from __future__ import annotations

import csv
import logging
import os
import sys
import re
import time
from datetime import date, datetime
from pathlib import Path
from typing import Any

import fire  # type: ignore[import-untyped]
import git
from atlassian import Jira
from dx_core.utils import jira_utils
from requests.exceptions import HTTPError

logger = logging.getLogger(__name__)
logging.basicConfig(level=logging.INFO)

JIRA_URL = "https://rb-tracker.bosch.com:443/tracker08"
JIRA_PROJECT = "MPCGIV"
JIRA_TEAM_FIELD = "customfield_26620"
AFFECTED_BRANCH = "develop"
MAX_SUMMARY_LENGTH = 200
JIRA_QAC_EPIC_CODE = "MPCGIV-6301"  # JIRA epic for QAC findings
JIRA_COMPILER_EPIC_CODE = "MPCGIV-6302"  # JIRA epic for Compiler findings
JIRA_COVERITY_EPIC_CODE = "MPCGIV-6303"  # JIRA epic for Coverity findings


def create_quality_diff_problem_tickets(
    path_to_file_with_gaps: str, jira_url: str = None, branch_name: str = None, jira_token: str = None
) -> list:
    """Checks if tickets exist and creates missing problem tickets."""
    problem_string = ""
    if "QacReport" in path_to_file_with_gaps:
        problem_string = "New QAC warning(s) found"
    elif "CompilerWarningReport" in path_to_file_with_gaps:
        problem_string = "New Compiler warning(s) found"
    elif "CoverityReport" in path_to_file_with_gaps:
        problem_string = "New Coverity issue(s) found"
    else:
        print(
        """Path to file with gaps which was provided
        could not be matched to: qac, compiler warning, coverity.
        Please check the file naming again."""
        )
        return []

    return create_jira_problem_tickets(
        path_to_file_with_gaps, jira_url, branch_name, problem_string, jira_token
    )


def create_jira_problem_tickets(
    path_to_file_with_gaps: str, jira_url: str, branch_name: str, problem_string: str, jira_token: str
) -> list:
    """Checks if tickets exist and creates missing problem tickets.

    The description is having information on which branch was checked
    and where the report is located that was used to create these tickets.

    Assigning the problem tickets is done based on last editor of
    the file which is provided by git (last commit is used).
    Team and components are also taken and assigned from the column "Team" in the CSV report if available,

    For affected version is either also taken from last commit
    linked ticket (if not empty) or the current version is set.

    Args:
        path_to_file_with_gaps(str): path to list of files with gaps
        jira_url (str): jira url (if empty, uses JIRA_URL default)
        branch_name (str): current branch that is checked (if empty, uses AFFECTED_BRANCH default)
        problem_string (str): string describing the issue briefly

    Returns:
        list[dict]: list of created tickets
    """
    # Use default values if not provided
    if not jira_url:
        jira_url = JIRA_URL
    if not branch_name:
        branch_name = AFFECTED_BRANCH
    if not jira_token:
        token = os.environ.get("APIKEYJIRA", "")
        if token == "":
            print("❌ No jira token provided, please check your env variable APIKEYJIRA or pass your token using param --jira-token.")
            sys.exit(1)
    else:
        token = jira_token

    jira = Jira(url=jira_url, token=token)
    current_version = _get_current_version(jira)
    repo = git.Repo(".", search_parent_directories=True)

    table_header: list[str] = []
    table_body: list[list[str]] = []

    with Path(path_to_file_with_gaps).open() as gap_file:
        csv_reader = csv.reader(gap_file)
        for line in csv_reader:
            if not table_header:
                table_header = line
            else:
                table_body.append(line)
    ticket_dicts: list = []
    file_path_index: int = _get_index_for_file_path(table_header, problem_string)
    summary_prefix: str = problem_string + " detected in file: "
    existing_tickets_in_system: dict[Any, Any] | None = _get_list_of_existing_tickets_in_system(jira, problem_string)

    for list_item in table_body:
        file_path: str = list_item[file_path_index]
        # Safe handling of file paths: normalize workspace-specific paths
        file_path = _normalize_file_path(file_path)
        if (
            existing_tickets_in_system is not None
            and not _quality_diff_ticket_exists(existing_tickets_in_system, file_path)
            and _ticket_was_not_yet_created_in_this_run(ticket_dicts, file_path)
        ):
            time.sleep(0.25)  # added to not get into jira http error
            properties = _get_properties_from_last_editor_of_file(file_path, jira, repo)

            # Extract team from CSV data
            csv_team_id, csv_team_name = _extract_team_from_csv(list_item, table_header)

            # Use CSV team if available, otherwise default to MPC4_CX+INT
            final_team_name = csv_team_name if csv_team_name else "MPC4_CX+INT"
            final_team_id = csv_team_id if csv_team_id else "30126"  # Default ID for MPC4_CX+INT

            # Components use the team name
            if final_team_name == "MPC4_CX+INT":
                final_components = "MPC4_INT+CX" # Specific case for component naming on MPC4 JIRA
            else:
                final_components = final_team_name

            ticket_dicts.append(
                {
                    "fields": {
                        "project": {"key": JIRA_PROJECT},
                        "description": _create_description_for_ticket(
                            file_path,
                            table_header,
                            [row for row in table_body if file_path in row],
                            properties["key"],
                            branch_name,
                            problem_string,
                        ),
                        "labels": _create_labels_for_ticket(problem_string),
                        "summary": (summary_prefix + file_path)[:MAX_SUMMARY_LENGTH],
                        "issuetype": {"name": "Problem"},
                        "versions": (
                            properties["versions"]
                            if (len(properties["versions"]) > 0)
                            else [{"name": current_version}]
                        ),
                        "assignee": {"name": properties["user_id"]},
                        "components": [{"name": final_components}],
                        JIRA_TEAM_FIELD: final_team_id,  # Use team ID as string for Team field
                        "customfield_26726": {"value": "Other"},  # Problem Type shall be not set
                        "customfield_26727": {"value": "Project Internal"},  # Origin
                        "customfield_26728": {"value": "Medium"},  # Severity
                        "customfield_29720": _create_stakeholder_summary(),  # stakeholder summary
                        "customfield_32922": _create_severity_explanation_text(),  # severity explanation
                        "customfield_35520": {"value": "No"},  # security relevance
                        "customfield_31220": {"value": "No"},  # safety relevance
                        "customfield_11420": JIRA_QAC_EPIC_CODE if "QAC" in problem_string else
                            JIRA_COMPILER_EPIC_CODE if "Compiler" in problem_string else
                            JIRA_COVERITY_EPIC_CODE if "Coverity" in problem_string else "",  # Epic Link
                        "customfield_33921": {"value": "Software Static Code Analysis"}, # Detection Activity, default value: Software Static Code Analysis
                        "customfield_33922": {"value": "Software Implementation"}, # Injection Activity, default value: Software Implementation
                    }
                }
            )
        # else:
        #     print(f"⚠️ Ticket exists for file: {file_path}")

    # return _create_tickets(ticket_dicts, jira)
    return [] # Use for debugging assignee issues on pipeline (not create ticket), remove later


def _normalize_file_path(file_path: str) -> str:
    """Normalize file paths by removing workspace-specific prefixes and leading slashes.

    This handles paths like:
    - __w/2/.../file.c -> fv_if/file.c
    - /fv_if/file.c -> fv_if/file.c
    - fv_if/file.c -> fv_if/file.c

    Args:
        file_path: The original file path from the report

    Returns:
        Normalized file path relative to the repository root
    """
    if not file_path:
        return file_path

    # Strip the first slash off since otherwise the commit cannot be found
    normalized_path = file_path.lstrip("/")

    # Get current repository name dynamically
    try:
        repo = git.Repo(".", search_parent_directories=True)
        repo_name = Path(repo.working_tree_dir).name if repo.working_tree_dir else Path.cwd().name
    except:
        repo_name = Path.cwd().name  # fallback to current working directory name

    # Pattern to match __w/X/<repo_name>/ at the beginning
    workspace_pattern = rf"^__w/\d+/{re.escape(repo_name)}/"
    normalized_path = re.sub(workspace_pattern, "", normalized_path)

    # Also handle any remaining leading slashes after pattern removal
    normalized_path = normalized_path.lstrip("/")

    return normalized_path


def _ticket_was_not_yet_created_in_this_run(tickets: list, file_path: str) -> bool:
    return_value = True
    for ticket_dict in tickets:
        if any(any(file_path in s for s in subList.values()) for subList in ticket_dict.values()):
            return False
    return return_value


def _extract_team_from_csv(csv_row: list[str], table_header: list[str]) -> tuple[str, str]:
    """Extract team from CSV row data.

    Args:
        csv_row: The CSV row data
        table_header: The CSV header row

    Returns:
        tuple[str, str]: (team_id, team_name) - team_id for JIRA Team field, team_name for Components
    """
    team_id = ""
    team_name = ""

    # Get team from CSV if 'Team' column exists
    if "Team" in table_header:
        team_index = table_header.index("Team")
        if team_index < len(csv_row):
            team_from_csv = csv_row[team_index].strip()
            if team_from_csv:
                # Handle multiple team values separated by various delimiters
                team_values = []
                for delimiter in [',', ';', '/', '|']:
                    if delimiter in team_from_csv:
                        team_values = [t.strip() for t in team_from_csv.split(delimiter) if t.strip()]
                        break

                if not team_values:
                    team_values = [team_from_csv]

                # Prioritize the rightmost (last) team value
                rightmost_team = team_values[-1] if team_values else team_from_csv

                # Find best matching team name and ID from JIRA teams
                team_name, team_id = _find_best_matching_team_name_and_id(rightmost_team)

    return team_id, team_name


def _find_best_matching_team_name_and_id(team_name_from_csv: str) -> tuple[str, str]:
    """Find the best matching team from CSV and return both name and ID.

    Args:
        team_name_from_csv: Team name from the CSV report

    Returns:
        tuple[str, str]: (team_name, team_id) - team_name for Components, team_id for Team field
    """
    # Team ID to Name mapping from JIRA
    TEAM_MAPPING = {
        "29976": "MPC4_SYS-Arch",
        "29977": "MPC4_SW-Arch",
        "29979": "MPC4_Security_Engineering",
        "29980": "MPC4_OTA",
        "29981": "MPC4_SystemTesting",
        "29982": "MPC4_HSW_BSP",
        "29983": "MPC4_HSW_SSM",
        "29984": "MPC4_FM",
        "29985": "MPC4_DIA",
        "29986": "MPC4_COM",
        "29987": "MPC4_PDM",
        "29988": "MPC4_BSW",
        "30114": "MPC4_Enablers",
        "30155": "MPC4_CUBAS_Int",
        "30637": "MPC4_PMT",
        "30638": "MPC4_Safety",
        "30126": "MPC4_CX+INT",
    }

    # Reverse mapping: Team Name to Team ID
    NAME_TO_ID_MAPPING = {name: team_id for team_id, name in TEAM_MAPPING.items()}

    csv_team_clean = team_name_from_csv.lower().strip()

    team_name = ""
    if "sw-arch" in csv_team_clean or "sw_arch" in csv_team_clean:
        team_name = "MPC4_SW-Arch"
    elif "sys-arch" in csv_team_clean or "sys" in csv_team_clean:
        team_name = "MPC4_SYS-Arch"
    elif "test" in csv_team_clean:
        team_name = "MPC4_SystemTesting"
    elif "pdm" in csv_team_clean:
        team_name = "MPC4_PDM"
    elif "dia" in csv_team_clean:
        team_name = "MPC4_DIA"
    elif "com" in csv_team_clean:
        team_name = "MPC4_COM"
    elif "bsw" in csv_team_clean:
        team_name = "MPC4_BSW"
    elif "security" in csv_team_clean:
        team_name = "MPC4_Security_Engineering"
    elif "bsp" in csv_team_clean:
        team_name = "MPC4_HSW_BSP"
    elif "ssm" in csv_team_clean:
        team_name = "MPC4_HSW_SSM"
    elif "int" in csv_team_clean or "cx" in csv_team_clean:
        team_name = "MPC4_CX+INT"
    elif "cubas" in csv_team_clean:
        team_name = "MPC4_CUBAS_Int"
    elif "ota" in csv_team_clean:
        team_name = "MPC4_OTA"
    elif "fm" in csv_team_clean:
        team_name = "MPC4_FM"
    else:
        # Default team if no pattern matches
        team_name = "MPC4_CX+INT"

    # Get the team ID from the mapping
    team_id = NAME_TO_ID_MAPPING.get(team_name)

    return team_name, team_id


def _get_index_for_file_path(table_header: list[str], problem_string: str) -> int:
    file_path_index = 0
    if "QAC" in problem_string:
        file_path_index = table_header.index("Filename")  # QAC reports use "Filename" column
    elif "Compiler" in problem_string:
        file_path_index = table_header.index("File path")  # Compiler warnings use "File path" column
    elif "Coverity" in problem_string:
        file_path_index = table_header.index("strippedMainEventFilePathname")  # Coverity uses "strippedMainEventFilePathname"
    return file_path_index


def _create_labels_for_ticket(summary_substring: str) -> list[str]:
    if "QAC" in summary_substring:
        # The \u002b is the Unicode representation for the plus sign (+), so QAC\u002b\u002b translates to QAC++.
        return ["QAC\u002b\u002b", "QACPP"]
    if "Compiler" in summary_substring:
        return ["COMPILER_WARNINGS"]
    if "Coverity" in summary_substring:
        return ["COVERITY"]
    return []


def _create_severity_explanation_text() -> str:
    return "Severity is set to medium because of 'Quality issues detected in code analysis.'"


def _create_stakeholder_summary() -> str:
    return (
        "*-Which component(s) is/are affected?*\n\n"
        "*-What is not working?*\n\n"
        "*-What are Impact and Risk from a stakeholder perspective?*\n\n"
        "*-What is the Probability?*\n\n"
        "*-What are Risk mitigation measures?*\n\n"
        "*-Is an [Errata necessary|http://abt-prolib.de.bosch.com/stages/#/workspace/203/_vv/process/activity/_3ScWkIwHcROGMu4Qwjwi4g]?*\n"
        "{*}-->{*}if yes please start the [process|http://abt-prolib.de.bosch.com/stages/#/workspace/203/_vv/process/activity/_ZlGLoOyvvWO7DN4Sc9b6jQ] and give the Errata-ID, if no give a justification.\n\n"
        "*-(optional) Contact person in case of Questions (if it is not the assignee)*\n\n"
        "(on) Stakeholder summary is only needed to be filled for medium and strong severity."
    )


def _create_description_for_ticket(
    file_path: str,
    table_header: list[str],
    table_body: list[list[str]],
    linked_ticket_key: str,
    current_branch: str,
    category: str,
) -> str:
    issue_to_fix: str = category.replace("found", "")

    # Specific filter for Coverity report to keep descriptions concise
    # since Coverity report contains too many columns
    if "Coverity" in category:

        coverity_columns = [
            "strippedMainEventFilePathname",
            "checkerName",
            "subcategory",
            "mainEventLineNumber",
            "functionDisplayName",
            "category",
            "impact",
            "subcategoryShortDescription",
            "mainEventDescription",
            "cid"
        ]

        filtered_header = []
        column_indices = []

        for col in coverity_columns:
            if col in table_header:
                filtered_header.append(col)
                column_indices.append(table_header.index(col))

        filtered_body = []
        for row in table_body:
            filtered_row = []
            for index in column_indices:
                if index < len(row):
                    filtered_row.append(row[index])
                else:
                    filtered_row.append(" ")  # Empty cell placeholder
            filtered_body.append(filtered_row)

        # Use filtered data for table string
        working_header = filtered_header
        working_body = filtered_body

    else:
        # For QAC and Compiler Warning, use default columns from report
        working_header = table_header
        working_body = table_body

    # Create the table string with the working header and body
    table_string: str = "||" + "||".join(working_header) + "||\n"
    for row in working_body:
        # for empty cells jira needs at least a space
        list_of_entries = [" " if row_entry == "" else row_entry for row_entry in row]
        table_string += "|" + "|".join(list_of_entries) + "|\n"
        
    print(f"Generated table string for file {file_path}:\n{table_string}")

    return (
        "*Observed result or behavior*:\n"
        f"Quality diff check detected {issue_to_fix.lower()} in the following file:\n"
        f"* {file_path}\n\n"
        "Details from report:\n"
        f"{table_string}"
        "\n"
        "*Expected result or behavior*:\n"
        f"{issue_to_fix} should be fixed or properly suppressed/deviated. Add either a deviation/suppression in the code or fix the underlying issue.\n\n"
        "*Conditions where it occurred / Performed steps:*\n"
        "Quality diff check was performed on:\n"
        f"* Branch/Commit: {current_branch}\n"
        "-----"
        "\n"
        "~+Additional hints:+~\n"
        f"~This ticket was created automatically by the 'Quality diff checker and JIRA automation ticket creation' utils.~"
        "\n"
        f"~Assignee, affected Version, Team and components were set based on last commit of the file, which in this case was: {linked_ticket_key}.~"
        "\n"
        "~If you think you were wrongly assigned, then please assign your team problem manager.~"
    )


def _create_tickets(ticket_dicts: list[dict], jira: Jira) -> list:
    created_tickets = []
    if len(ticket_dicts):
        print("Creating new tickets in Jira: ")
        try:
            created_tickets = Jira.create_issues(jira, ticket_dicts)

            # Generate and display ticket URLs
            if created_tickets and 'issues' in created_tickets:
                print("\n🎫 Created JIRA ticket(s):")
                base_url = jira.url.rstrip('/')  # Remove trailing slash if present

                for issue in created_tickets['issues']:
                    ticket_key = issue['key']
                    ticket_url = f"{base_url}/browse/{ticket_key}"
                    print(f"• {ticket_key}: {ticket_url}")
                print()  # Add empty line for better formatting

        except HTTPError as e:
            logger.error(f" HTTPError with error code {e.response.status_code} occurred.")
            logger.error(f"Response text: {e.response.text}")
        # print(created_tickets)
    else:
        print("No new tickets created because list of new findings was empty.")
    return created_tickets


def _get_list_of_existing_tickets_in_system(jira: Jira, search_term: str ) -> dict[Any, Any] | None:
    query = (
        'project = "'
        + JIRA_PROJECT
        + '"'
        + " and issuetype = Problem"
        + " and (status != Closed or resolution = 'Limitation Accepted')"
        + ' and summary ~ "'
        + search_term
        + '"'
    )  # look for same summary and issuetype
    print(f"Running jql query: {query}")
    return jira.jql(query, fields=["summary"], limit=300)


def _quality_diff_ticket_exists(existing_tickets_in_system: dict, file_path: str) -> bool:
    return any(file_path in ticket["fields"]["summary"] for ticket in existing_tickets_in_system["issues"])


def _get_last_commit_infos(file_path: str, repo: git.Repo) -> dict:
    commits_list = list(repo.iter_commits(paths=file_path, max_count=1))

    # for commit in commits_list:
    #     print(f"\nIterate commits for file {file_path} is {commit.hexsha} with message: {commit.message}")

    if commits_list:
        if isinstance(commits_list[0].message, str):
            commit_message = commits_list[0].message
        else:
            commit_message = (
                commits_list[0].message.tobytes()
                if isinstance(commits_list[0].message, memoryview)
                else commits_list[0].message
            ).decode()
        # get the ticket id from the commit message
        regex_for_ticket_id = re.escape(JIRA_PROJECT) + r"-\d+"
        regex_search_result = re.search(regex_for_ticket_id, commit_message)
        ticket_id = ""
        if regex_search_result:
            ticket_id = regex_search_result.group()

        # getting jira user could provoke http error because of too many requests
        # that's why we set the assignee user_name as empty and overwrite it later
        # by using assignee of the ticket
        # email_address = repo.git.show("-s", "--format=%ae", commits_list[0].hexsha)
        # jira_search_result = jira.user_find_by_user_string(email_address)

        user_name = ""

        return {"ticket_id": ticket_id, "user_id": user_name}
    return {}


def _get_properties_from_last_editor_of_file(file_path: str, jira: Jira, repo: git.Repo) -> dict:
    """Extracts the necessary information from commit message and attached jira issue.

    If the jira issue cannot be found (e.g. because test tracker is used or some other issue
    occurred) only key and user_id will be filled and a warning will be displayed in log file.

    Args:
        file_path (str): path to affected file in repo.
        jira (Jira): jira api object to get the versions from.
        repo (git.Repo): repo to search the file in.

    Returns:
        dict: containing information for the problem ticket like key, team, components,
              affected version and user id.
    """
    key = ""
    team = ""
    user_id = ""
    components = []
    version = []
    commit_infos = _get_last_commit_infos(file_path, repo)
    if commit_infos:
        user_id = commit_infos["user_id"]
        key = commit_infos["ticket_id"]

        if key:
            print(f"Found commit associated with ticket {key} for file {file_path}")

            try:
                jira_issue = jira.get_issue(
                    key, fields=[JIRA_TEAM_FIELD, "components", "fixVersions", "assignee"]
                )
            except HTTPError as err:
                jira_issue = None
                logger.warning(
                    f"Was not able to find {key} in jira. File which is affected is {file_path}. Please check if this is a bug in the tool or due to wrong jira url ({jira.url}): {err}"
                )
        else:
            print(f"⚠️ No commit associated with ticket found for file {file_path}, assignee will not be set.")
            jira_issue = None

        # extract the team id, component, fixVersion and assignee from jira issue mentioned in commit message
        if jira_issue:
            if JIRA_TEAM_FIELD in jira_issue["fields"] and jira_issue["fields"][JIRA_TEAM_FIELD]:
                team = str(jira_issue["fields"][JIRA_TEAM_FIELD]["id"])
            if "components" in jira_issue["fields"]:
                components = jira_issue["fields"]["components"]
            if "fixVersions" in jira_issue["fields"]:
                version = jira_issue["fields"]["fixVersions"]
            if (
                "assignee" in jira_issue["fields"]
                and jira_issue["fields"]["assignee"]
                and jira.is_active_user(jira_issue["fields"]["assignee"]["name"])
            ):
                user_id = jira_issue["fields"]["assignee"]["name"]
    return {"key": key, "team": team, "components": components, "versions": version, "user_id": user_id}


def _get_current_version(jira: Jira) -> str:
    """Searches the current Jira version.

    The search is done based on if today is within the set start and release date of the version.

    Args:
        jira (Jira): jira api object to get the versions from.

    Returns:
        str: the current develop version name or empty string if not found.
    """
    versions = jira.get_project_versions(JIRA_PROJECT)
    today = date.today()
    for version in versions:
        if "startDate" in version and "releaseDate" in version:
            version_start = datetime.strptime(version["startDate"], "%Y-%m-%d").date()
            version_end = datetime.strptime(version["releaseDate"], "%Y-%m-%d").date()
            # return the latest version on develop
            if (version_start <= today <= version_end):
                return version["name"]
    print("⚠️ Could not filter fitting release version in JIRA, setting affected version default to 'Project Implementation Phase'.")
    return "Project Implementation Phase"


def cli() -> None:
    """Calls the create_quality_diff_problem_tickets method with fire.Fire."""
    fire.Fire(create_quality_diff_problem_tickets)


if __name__ == "__main__":
    cli()
