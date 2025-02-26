#!/usr/bin/env python3

import xml.etree.ElementTree as ET
import sys
import argparse


class CoverageData:
    def __init__(self, ter: int, statement_ter: int):
        self.ter = ter
        self.statement_ter = statement_ter

    def decision_coverage(self) -> int:
        return self.ter

    def statement_coverage(self) -> int:
        return self.statement_ter


def parse_report(filename: str, source_dir: str) -> ({}, CoverageData):
    tree = ET.parse(filename)
    root = tree.getroot()

    files = {}

    for file in root.findall("file"):
        name = file.get("name")

        # cannot have duplicates
        assert name not in files

        # strip pipeline specific prefix
        pos = name.find(source_dir)
        assert pos != -1
        name = name[pos:]

        summary = file.find("file_summary")

        ter = summary.find("ter").text
        statement_ter = summary.find("statement_ter").text

        files[name] = CoverageData(int(ter), int(statement_ter))

    ovr = root.find("overall_summary")
    total = CoverageData(int(ovr.find("ter").text), int(ovr.find("statement_ter").text))

    return files, total


def run_mode_all(new_files, old_files, threshold: int) -> int:
    problems = {}

    for name, data in new_files.items():
        problems[name] = {
            "errors": [],
            "warnings": [],
        }

        # check threshold
        decision_coverage = data.decision_coverage()
        if decision_coverage < threshold:
            problems[name]["errors"].append(
                f"decision coverage({decision_coverage}%) must be >= {threshold}%"
            )
        statement_coverage = data.statement_coverage()
        if statement_coverage < threshold:
            problems[name]["errors"].append(
                f"statement coverage({statement_coverage}%) must be >= {threshold}%"
            )

        if name in old_files:
            # check also if new coverage is less than the old one
            old_data = old_files[name]

            old_decision_coverage = old_data.decision_coverage()
            if decision_coverage < old_decision_coverage:
                problems[name]["warnings"].append(
                    f"new decision coverage({decision_coverage}%) is < than old one({old_decision_coverage}%)"
                )
            old_statement_coverage = old_data.statement_coverage()
            if statement_coverage < old_statement_coverage:
                problems[name]["warnings"].append(
                    f"new statement coverage({statement_coverage}%) is < than old one({old_statement_coverage}%)"
                )

        # remove files for which nothing was found
        if len(problems[name]["errors"]) == 0 and len(problems[name]["warnings"]) == 0:
            del problems[name]

    if len(problems) != 0:
        have_errors = False
        have_warnings = False
        for name, value in sorted(problems.items()):
            print(f"{name}:")
            errors = value["errors"]
            for err in errors:
                have_errors = True
                print(f"\tERROR: {err}")
            warnings = value["warnings"]
            for warn in warnings:
                have_warnings = True
                print(f"\tWARNING: {warn}")

        if have_errors:
            return 1

        if have_warnings:
            return 2

    return 0


def run_mode_delta(new_files, old_files, threshold: int):
    problems = {}

    for name, data in new_files.items():
        problems[name] = {
            "errors": [],
            "warnings": [],
        }

        decision_coverage = data.decision_coverage()
        if name in old_files:
            old_data = old_files[name]
            old_decision_coverage = old_data.decision_coverage()
            msg = f"new decision coverage({decision_coverage}%) is < than old one({old_decision_coverage}%)"
            if decision_coverage < threshold and old_decision_coverage >= threshold:
                problems[name]["errors"].append(msg)
            elif decision_coverage < old_decision_coverage:
                problems[name]["warnings"].append(msg)
        else:
            if decision_coverage < threshold:
                problems[name]["errors"].append(
                    f"decision coverage({decision_coverage}%) must be >= {threshold}%"
                )

        statement_coverage = data.statement_coverage()
        if name in old_files:
            old_data = old_files[name]
            old_statement_coverage = old_data.statement_coverage()
            msg = f"new statement coverage({statement_coverage}%) is < than old one({old_statement_coverage}%)"
            if statement_coverage < threshold and old_statement_coverage >= threshold:
                problems[name]["errors"].append(msg)
            elif statement_coverage < old_statement_coverage:
                problems[name]["warnings"].append(msg)
        else:
            if statement_coverage < threshold:
                problems[name]["errors"].append(
                    f"statement coverage({statement_coverage}%) must be >= {threshold}%"
                )

        # remove files for which nothing was found
        if len(problems[name]["errors"]) == 0 and len(problems[name]["warnings"]) == 0:
            del problems[name]

    if len(problems) != 0:
        have_errors = False
        have_warnings = False
        for name, value in sorted(problems.items()):
            print(f"{name}:")
            errors = value["errors"]
            for err in errors:
                have_errors = True
                print(f"\tERROR: {err}")
            warnings = value["warnings"]
            for warn in warnings:
                have_warnings = True
                print(f"\tWARNING: {warn}")

        if have_errors:
            return 1

        if have_warnings:
            return 2

    return 0


def main():
    parser = argparse.ArgumentParser(
        formatter_class=argparse.RawDescriptionHelpFormatter,
        description="""Check if coverage is decreased.

Run modes(-m flag):
- all
  report all files that are under threshold

- delta
  report files that are under threshold only if they are not present in the old report
  or their new coverage is less than the old one and the old one is over the threshold

This script returns:
0 - for success
1 - for errors
2 - for warnings
3 - for overall coverage error
""",
    )

    parser.add_argument(
        "old_report",
        help="specify old XML file",
        metavar="old",
        nargs=1,
        type=str,
    )
    parser.add_argument(
        "new_report",
        help="specify new XML file",
        metavar="new",
        nargs=1,
        type=str,
    )
    parser.add_argument(
        "-m",
        "--mode",
        help="specify run mode",
        type=str,
        required=True,
        choices=["all", "delta"],
    )
    parser.add_argument(
        "-t",
        "--threshold",
        help="specify coverage threshold",
        type=int,
        required=True,
    )
    parser.add_argument(
        "-s",
        "--source-dir",
        help="specify source directory name(e.g. source, src)",
        type=str,
        required=True,
    )

    args = parser.parse_args()

    args.old_report = args.old_report[0]
    args.new_report = args.new_report[0]

    old_files, _ = parse_report(args.old_report, args.source_dir)
    new_files, total = parse_report(args.new_report, args.source_dir)

    rc = 0
    if args.mode == "all":
        rc = run_mode_all(new_files, old_files, args.threshold)
    elif args.mode == "delta":
        rc = run_mode_delta(new_files, old_files, args.threshold)

    if (
        total.decision_coverage() < args.threshold
        or total.statement_coverage() < args.threshold
    ):
        t = args.threshold
        d = total.decision_coverage()
        s = total.statement_coverage()
        print(f"ERROR: overall coverage is < {t}%: decision={d}%, statement={s}%")
        rc = 3

    sys.exit(rc)


if __name__ == "__main__":
    main()
