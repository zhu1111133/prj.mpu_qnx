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

"""
process_compliance_check module
"""

import argparse
import os

from globals import LOGGER
from utils import parse_arguments, post_comment_to_pullrequest_code_coverage, post_comment_to_pullrequest_sca

def process_compliance_check():
    """
    process_compliance_check function

    Usage: 
    python3 tools/process_check/process_compliance_check.py -dc 90 -sc 90 -d <domain> -b <branch> -i <buildid> -w 300

    Argument list:
        - -dc is the threshold for decision coverage                            
        - -sc is threshold for statement coverage                               
        - -d is domain                                                          
        - -b is source branch name                                              
        - -i current build id
        - -w waiting time for fetching sca report (in second) (optional: default=300)                          
        - -u is username (optional)                                           
    """

    main_logger = LOGGER.getChild(__name__)
    main_logger.info(120 * "-")
    main_logger.info("-------->@process_compliance_check")

    args: argparse.Namespace = parse_arguments()

    # skipping for VRTEonLinux
    if args.domain == "VRTEonLinux":
        main_logger.info("-------->@skipping_for_VRTEonLinux")
        return

    build_reason = os.environ["BUILD_REASON"]
    if build_reason == "PullRequest":
        main_logger.info("Build Reason: %s", build_reason)
        post_comment_to_pullrequest_code_coverage(args=args)
        # Deactivated the SCA warnings comments, as currently SCA is not run for PRs.
        # post_comment_to_pullrequest_sca(args=args)
    else:
        main_logger.info("Build Reason: %s", build_reason)

    main_logger.info(120 * "-")

# main
if __name__ == "__main__":
    process_compliance_check()
