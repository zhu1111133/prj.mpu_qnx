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
post_heap_allocation_summary Module
"""

import argparse
import os

from globals import LOGGER
from utils import parse_heap_report_arguments, post_comment_to_pullrequest_heap_allocation

def post_heap_allocation_summary():
    """
    post_heap_allocation_summary
    """

    main_logger = LOGGER.getChild(__name__)
    main_logger.info(120 * "-")
    main_logger.info("-------->@post_heap_allocation_summary")

    args: argparse.Namespace = parse_heap_report_arguments()

    # skipping for VRTEonLinux
    if args.domain == "VRTEonLinux":
        main_logger.info("-------->@skipping_for_VRTEonLinux")
        return

    build_reason = os.environ["BUILD_REASON"]
    main_logger.info("Build Reason: %s", build_reason)
    if build_reason == "PullRequest":
        try:
            post_comment_to_pullrequest_heap_allocation(args=args)
        except Exception as exception:
            main_logger.error(
                "Exception while getting heap allocation report. Error: %s", exception
            )

    main_logger.info(120 * "-")


if __name__ == "__main__":
    post_heap_allocation_summary()
