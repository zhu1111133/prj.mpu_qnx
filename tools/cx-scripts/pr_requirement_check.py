# //=============================================================================
# //  C O P Y R I G H T
# //-----------------------------------------------------------------------------
# /// @copyright (c) 2024 - 2028 by Robert Bosch GmbH. All rights reserved.
# //
# //  The reproduction, distribution and utilization of this file as
# //  well as the communication of its contents to others without express
# //  authorization is prohibited. Offenders will be held liable for the
# //  payment of damages. All rights reserved in the event of the grant
# //  of a patent, utility model or design.
# //=============================================================================
# //  P R O J E C T   I N F O R M A T I O N
# //-----------------------------------------------------------------------------
# //     Projectname: FVG4
# //  Target systems:
# //       Compilers: Python3
# //=============================================================================
# //  I N I T I A L   A U T H O R   I D E N T I T Y
# //-----------------------------------------------------------------------------
# //            Name: Poonkundran Puratchimani
# //      Department: MS/EDX3-XC
# //=============================================================================
"""
@file  pr_requirement_check.py
@brief This script fetches the requirement link status of T&R and post it in the Pull request
@author Poonkundran Puratchimani (MS/EDX3-XC)
"""

import os
import sys
import json
import argparse
import logging
import re
import requests
from requests.exceptions import JSONDecodeError

logging.basicConfig(level=logging.DEBUG)

JIRA_URL = 'https://rb-tracker.bosch.com/tracker08/rest/api/2/issue/'
GITHUB_URL = 'https://github.boschdevcloud.com/api/v3/repos'

def post_comment(pr_id, gh_token, repo_name, result, status):
    """
    Jira requirement status will be posted as comment to Pull request

    Args:
        pr_id (str): Pull request number
        gh_token (str): GitHub token
        repo_name (str): repository name
        result: The result of the requirement link to decide success or warning
        status (str): This message will get posted in the PR comments

    Returns:
        None: Comment will be posted to PR
    """
    try:
        url = f'{GITHUB_URL}/{repo_name}/issues/{pr_id}/comments'

        comment = ''

        headers = {
            'Authorization': f'token {gh_token}',
            'Accept': 'application/vnd.github.v3+json'
        }

        if result in ['No release note field','No system test label','Requirement is not linked']:
            comment = f'🚦 **PROCESS PIPELINE CHECKER STATUS** 🚦\n ⛔⛔⛔ **FAILURE:** ⛔⛔⛔ {status}'
        elif result == 'T&R is linked to a valid requirement':
            comment = f'🚦 **PROCESS PIPELINE CHECKER STATUS** 🚦\n ✅ **SUCCESS** {status}'
        elif result == 'This stage is skipped':
            comment = f'🚦 **PROCESS PIPELINE CHECKER STATUS** 🚦\n ℹ️ {status}'

        payload = {
            'body': comment
        }

        response = requests.post(url, headers=headers, json=payload, timeout=(3.05, 30))

        if response.status_code == 201:
            logging.info("Comment posted successfully!")
        else:
            logging.info("Failed to post comment. Status code: %s", response.status_code)
            logging.info(response.json())
            sys.exit('Exit')
        if result in ['No release note field','No system test label','Requirement is not linked']:
            logging.error(status)
            sys.exit('Exit')
    except requests.HTTPError as e:
        logging.error(f"HTTP Request error while fetching builds: {e}")
        raise
    except json.JSONDecodeError as e:
        logging.error(f"JSON decode error while parsing builds response: {e}")
        raise
    except Exception as e:
        logging.error(f"Unexpected error while fetching builds: {e}")
        raise

def api_request(jira_user, jira_password, url, json_name):
    """
    Fetches data from a Jira API endpoint and saves it to a JSON file.

    Args:
        jira_user (str): Jira username for authentication.
        jira_password (str): Jira password
        url (str): The Jira API endpoint URL.
        json_name (str): Filename to save the JSON response.

    Returns:
        None: Output is saved to a file instead of returned.

    Raises:
        ValueError: If the API response is not valid JSON.
        requests.exceptions.RequestException: For HTTP request errors.
    """
    try:
        response = requests.get(url, auth=(jira_user,jira_password), timeout=(3.05, 30))

        response.raise_for_status()

        try:
            json_data = response.json()
        except JSONDecodeError as e:
            raise ValueError(f"Invalid JSON response: {response.text}") from e

    except requests.HTTPError as e:
        logging.info("API request failed (%s): %s",e.response.status_code,e.response.text)
        sys.exit('Exit')
    # Save response to a JSON file
    with open(json_name, 'w', encoding='utf-8') as json_file:
        json.dump(json_data, json_file, indent=4)

def requirement_link_check(jira_user, jira_password, branch, pr_id, gh_token, repo):
    """
    Fetches data from a JSON file and check for requirement linking in the JIRA ticket

    Args:
        jira_user (str): Jira username for authentication.
        jira_password (str): Jira password
        branch (str): branch name

    Returns:
        result and status to post the comment in the PR

    Raises:
        Exception: If the JSON data is not valid
    """
    try:
        #variables
        release_note_field = ''
        repo_dir = os.getcwd()
        req_check = ''
        result = ''

        #get the issue_id from branch name
        temp = branch.split('/')[1]
        match = re.match(r"[A-Za-z]+-\d+", temp)
        if match:
            issue_id = match.group(0)
            logging.info('T&R Issue ID is %s',issue_id)
        else:
            logging.info("Branch name: %s, There is some issue to get T&R ID", branch)

        url = JIRA_URL + issue_id
        #Get the T&R issue details
        api_request(jira_user, jira_password, url, "issue_details.json")
        path_to_json = os.path.join(repo_dir,'issue_details.json')
        with open(path_to_json, encoding='utf-8') as f:
            json_data = json.load(f)
        #Condition to check Json file is not empty
        if len(json_data) != 0:
            try:
                issue_release_notes = json_data['fields']['customfield_27520']
                release_note_field = issue_release_notes[0]['value']
                release_note_field = release_note_field.lstrip().rstrip()
                logging.info('Release note field is %s', release_note_field)
            except (KeyError, IndexError, TypeError) as e:
                logging.info("An error occurred: %s",e)
                result = "No release note field"
                status = f"Release notes is empty for {issue_id}, please add the field to pass the stage"
                return result,status

        else:
            logging.error('T&R json details is empty/not valid for %s', issue_id)
            result = "Requirement is not linked"
            status = f"T&R json details is empty/not valid for {issue_id}"
            return result,status

        if release_note_field not in ['Non-functional Change','Performance update','Integration', 'Requirement Management (Docs AS Code)']:
            logging.info('Downloading the Requirement linking information from T&R ID %s', issue_id)
            url_r = JIRA_URL + issue_id + "/remotelink"
            api_request(jira_user, jira_password, url_r, "requirement_info.json")
            logging.info('\n')
            path_to_req_json = os.path.join(repo_dir,'requirement_info.json')
            with open(path_to_req_json, encoding="utf8") as file:
                json_req_data = json.load(file)
            if len(json_req_data) == 0:
                logging.error('Requirement is not linked to T&R %s', issue_id)
                result = "Requirement is not linked"
                status = f'Release Notes field is {release_note_field},Requirement is not linked to {issue_id}'
            else:
                status = f'The requirement linked to {issue_id} is '
                for item in json_req_data:
                    if item.get("relationship") == "implements requirement":
                        logging.info('The relationship type is %s', item.get("relationship"))
                        if "https://codey.playbook.bosch.tech/mpc4-mpu-qnx" in item['object']['url']:
                            logging.info('The requirement linked to %s is', issue_id)
                            logging.info(item['object']['url'])
                            logging.info(item['object']['title'])
                            result = "T&R is linked to a valid requirement"
                            status += f"\n {item['object']['title']} :: {item['object']['url']}"
                            req_check = 'True'
                if req_check != 'True':
                    logging.error('Requirement is not linked to T&R %s', issue_id)
                    result = "Requirement is not linked"
                    status = f"Release Notes field is {release_note_field},Requirement is not linked to T&R {issue_id}"
        else:
            logging.info('Stage is skipped,Release note field of ' + issue_id + ' is ' + release_note_field)
            result = "This stage is skipped"
            if release_note_field != 'Integration':
                logging.info('Additional reviewers will be added to verify the release note field is valid or not')
                add_reviewer(pr_id, gh_token, repo)
                status = f"This stage is skipped::Release note field of {issue_id} is {release_note_field}. Additional approval required from Process_review team"
            else:
                status = f"This stage is skipped::Release note field of {issue_id} is {release_note_field}"

        #Section to check labels set to systemtest_required or systemtest_NOT_Required
        if len(json_data) != 0:
            try:
                issue_label = json_data['fields']['labels']
                logging.info('Labels field is %s', issue_label)
                if "systemtest_NOT_Required" not in issue_label and "systemtest_required" not in issue_label:
                    result = "No system test label"
                    status = f"Labels field is missing in {issue_id}, please add either systemtest_required or systemtest_NOT_Required to pass the stage"
                    return result,status
            except (KeyError, IndexError, TypeError) as e:
                logging.info("An error occurred: %s",e)
                result = "No system test label"
                status = f"Labels field is empty for {issue_id}, please add either systemtest_required or systemtest_NOT_Required to pass the stage"
                return result,status

        return result, status
    except requests.HTTPError as e:
        logging.error(f"HTTP Request error while fetching builds: {e}")
        raise
    except json.JSONDecodeError as e:
        logging.error(f"JSON decode error while parsing builds response: {e}")
        raise
    except Exception as e:
        logging.error(f"Unexpected error while fetching builds: {e}")
        raise

def add_reviewer(pr_id, gh_token, repo_name):
    """
    Reviewers will be added to PR to verify whether the ticket is not a functional change

    Args:
        pr_id (str): Pull request number
        gh_token (str): Jira password
        repo_name (str): repository name

    Returns:
        None: Reviewers will be added to PR
    """
    try:
        url = f'{GITHUB_URL}/{repo_name}/pulls/{pr_id}/requested_reviewers'
        headers = {
                'Authorization': f'token {gh_token}',
                'Accept': 'application/vnd.github.v3+json'
        }

        payload = {
            "team_reviewers": ["process_review"]
        }

        response = requests.post(url, headers=headers, json=payload, timeout=(3.05, 30))

        if response.status_code == 201:
            logging.info("Reviewers added successfully!")
        else:
            logging.info("Failed to post comment. Status code: %s", response.status_code)
            logging.info(response.json())
    except requests.HTTPError as e:
        logging.error(f"HTTP Request error while fetching builds: {e}")
        raise
    except json.JSONDecodeError as e:
        logging.error(f"JSON decode error while parsing builds response: {e}")
        raise
    except Exception as e:
        logging.error(f"Unexpected error while fetching builds: {e}")
        raise

def main():
    """
    main function which calls requirement_link_check and post comment function
    """

    # Create argument parser
    parser = argparse.ArgumentParser(description='Get all the inputs needed to get the T&R details')
    # Define arguments
    parser.add_argument('--user', required=True, help='Username for JIRA')
    parser.add_argument('--password', required=True, help='Password for JIRA')
    parser.add_argument('--branch', required=True, help='From branch name T&R ID will be fetched')
    parser.add_argument('--pr_id', required=True, help='PR ID to post comment')
    parser.add_argument('--token', required=True, help='Token for GitHub authentication')
    parser.add_argument('--repo', required=True, help='repository name')

    # Parse arguments
    args = parser.parse_args()

    #get T&R requirement link status
    result, status = requirement_link_check(args.user, args.password, args.branch, args.pr_id, args.token, args.repo)

    #post comment to PR
    post_comment(args.pr_id, args.token, args.repo, result, status)

if __name__ == "__main__":
    main()