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
Module to check quality metrics and post it as PR comments.
"""

import argparse
import os
import sys

from globals import LOGGER
from utils import (
    parse_arguments,
    post_comment_to_pullrequest,
    post_comment_to_pullrequest_sca,
)


def check_quality_metrics():
    """
    Check quality metrics and post it as PR comments.

    Usage:

    For code coverage only,
    python3 pyutils.check_quality_metrics.check_quality_metrics -dc 90 -sc 90 -d <domain>

    For code coverage and sca,
    python3 pyutils.check_quality_metrics.check_quality_metrics -dc 90 -sc 90 -d <domain> --sca -b <branch> -i <buildid> -w 300

    Argument list:
        - -dc is the threshold for decision coverage
        - -sc is threshold for statement coverage
        - -d is domain
        - -sca to enable posting sca reports as PR comment or not
        - -rb reference branch to compare the coverage (optional)
        - -w waiting time for fetching sca report (in second) (optional: default=300)
        - -u is username (optional)
    """
    main_logger = LOGGER.getChild(__name__)
    main_logger.info(120 * "-")
    main_logger.info("-------->@check_quality_metrics")

    args: argparse.Namespace = parse_arguments()

    # skipping for VRTEonLinux
    if args.domain == "VRTEonLinux":
        main_logger.info("-------->@skipping_for_VRTEonLinux")
        return

    build_reason = os.environ["BUILD_REASON"]
    if build_reason == "PullRequest":
        main_logger.info("Build Reason: %s", build_reason)
        post_comment_to_pullrequest(args=args)
        if "--sca" in sys.argv:
            post_comment_to_pullrequest_sca(args=args)
    else:
        main_logger.info("Build Reason: %s", build_reason)

    main_logger.info(120 * "-")


if __name__ == "__main__":
    check_quality_metrics()
