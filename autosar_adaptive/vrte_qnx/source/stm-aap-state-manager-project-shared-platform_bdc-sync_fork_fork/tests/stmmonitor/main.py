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
# *  USAGE --> python3 tests/main.py -dc 100 -sc 100 -d $(domain)        *
# * -dc is the threshold for decision coverage                           *
# * -sc is threshold for statement coverage                              *
# * -d is domain                                                         *
# * -b is branch name (optional)                                         *
# * -u is username (optional)                                            *       
# * -i is current build id                                               *
# * -w is waiting time for fetching sca report (in seconds)              *
# (optional: default=300)                                                *
# * -u is username (optional)                                            *
# ************************************************************************

"""
main Module
"""

import argparse
import os

from globals import LOGGER
from utils import parse_arguments, post_comment_to_pullrequest_code_coverage, post_comment_to_pullrequest_sca


def main():
    """
    main
    """

    main_logger = LOGGER.getChild(__name__)
    main_logger.info(120 * "-")
    main_logger.info("-------->@main")

    args: argparse.Namespace = parse_arguments()

    # skipping for VRTEonLinux
    if args.domain == "VRTEonLinux":
        main_logger.info("-------->@skipping_for_VRTEonLinux")
        return

    build_reason = os.environ["BUILD_REASON"]
    main_logger.info("Build Reason: %s", build_reason)
    if build_reason == "PullRequest":
        try:
            post_comment_to_pullrequest_code_coverage(args=args)
            post_comment_to_pullrequest_sca(args=args)
        except Exception as exception:
            main_logger.error(
                "Exception while getting code coverage. Error: %s", exception
            )

    main_logger.info(120 * "-")


if __name__ == "__main__":
    main()
