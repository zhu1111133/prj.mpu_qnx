#===============================================================================================
# C O P Y R I G H T
#-----------------------------------------------------------------------------------------------
# (c) 2024 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
#
# The reproduction, distribution and utilization of this file as
# well as the communication of its contents to others without express
# authorization is prohibited. Offenders will be held liable for the
# payment of damages. All rights reserved in the event of the grant
# of a patent, utility model or design.
#===============================================================================================

import argparse
import summarize_heap_logs
import re
from pyutils.code_quality_monitor.azure_devops import AzureDevOps
from globals import CONFIG_LOGS_FOLDER, CONFIG_PR_REPORT_FILE_NAME, VARIANT_DOMAIN_NAMES

def determine_comment_status(heap_summary: str):
    """
    Determine the status of the PR comment. It is closed if there are no heap allocations, otherwise it is active.

    :param: heap_summary: heap summary

    :return: status of the PR comment
    """

    nr_allocations = int(re.search(r"Locations where memory is allocated dynamically\s+:\s+(\d+)", heap_summary).group(1))
    if nr_allocations == 0:
        return "closed"
    else:
        return "active"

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

def post_heap_trace_comment():
    """
    Post a comment on the PR with the heap summary.

    :return: None
    """

    # Get the heap summary
    with open(f"{CONFIG_LOGS_FOLDER}/{CONFIG_PR_REPORT_FILE_NAME}", "r") as f:
        heap_summary = f.read()

    # Create the json body for the REST API
    json_body = get_json_body(status=determine_comment_status(heap_summary), content=heap_summary)

    # Post the comment on the PR
    AzureDevOps().post_comment(json_body)

def main():
    """
    Parse the variant and domain names as positional args,
    before continuing to process the heap tracer logs.

    :return: None
    """
    parseargs = argparse.ArgumentParser()
    parseargs.add_argument("variant", help="The current variant for which the heap summary is being generated")
    parseargs.add_argument("domain", help="The current domain for which the heap summary is being generated")
    args = parseargs.parse_args()

    VARIANT_DOMAIN_NAMES['VAR'] = args.variant if args.variant else ""
    VARIANT_DOMAIN_NAMES['DOM'] = args.domain if args.domain else ""

    print("Summarizing heap logs...")
    summarize_heap_logs.main()
    print("Posting heap trace comment...")
    post_heap_trace_comment()

if __name__ == "__main__":
    main()
