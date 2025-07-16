"""extract timings report sumarry for all runned BTs
"""
# =============================================================================
#  C O P Y R I G H T
# -----------------------------------------------------------------------------
#  Copyright (c) 2023 by DENSO CORPORATION. All rights reserved.
#
#  This file is property of DENSO CORPORATION. Any unauthorized copy, use or
#  distribution is an offensive act against international law and may be
#  prosecuted under federal law. Its content is company confidential.
# =============================================================================

from lxml import etree
from json import dumps
from typing import Optional
import os
import argparse
from sys import stderr

DEFAULT_THRESHOLD = 60  # this can be modified accordingly


def get_args():
    parser = argparse.ArgumentParser(
        description='Script that reports timings of each BT ran on pipeline and locally')
    parser.add_argument("--threshold", help="designated threshold for BTs whose timings are above, will be reported as warnings.",
                        type=float, default=DEFAULT_THRESHOLD)
    return parser.parse_args()


def get_test_reports() -> list:
    return [
        f"_test_reports/_bt_reports/{file}"
        for file in os.listdir("_test_reports/_bt_reports/")
        if file.endswith("xml") and file.startswith("BT_")
    ]


def extract_timing(file: str) -> Optional[float]:
    tree = etree.parse(file)
    result = tree.xpath("/testsuites/testsuite/@time")
    return float(result[0]) if len(result) > 0 else None  # should not happen!


def sorted_by_values(dict1: dict) -> dict:
    return dict(sorted(dict1.items(), key=lambda item: item[1], reverse=True))


def print_result() -> None:
    args = get_args()
    reports = get_test_reports()
    timings = [extract_timing(file) for file in reports]
    d = {
        "tests":
            sorted_by_values({
                key.split("/")[2]: value
                for key, value in zip(reports, timings)
                if not key.endswith("xfailxml")
            }),
        "tests_which_last_more_than_threshold":
            sorted_by_values({
                key.split("/")[2]: value
                for key, value in zip(reports, timings)
                if value > args.threshold
            })
    }

    tests_above_threshold = len(
        d["tests_which_last_more_than_threshold"].keys())

    d["summary"] = {
        "total time elapsed": sum(timings),
        "regular tests": len(d["tests"].keys()),
        "tests with time above threshold": tests_above_threshold
    }

    json_content = dumps(d, indent=7)
    print(json_content)

    if tests_above_threshold > 0:
        print(
            '\033[1;33mWARNING: FOLLOWING TESTS HAVE TIMINGS ABOVE PROVIDED THRESHOLD:\033[0m', file=stderr)
        for test, time in d["tests_which_last_more_than_threshold"].items():
            print(f'\t{test} : took {time}s', file=stderr)
    else:
        print('\033[1;32mNO tests exceed treshold time limit\033[00m', file=stderr)


if __name__ == "__main__":
    print_result()
