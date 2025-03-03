#!/usr/bin/env python3

import xml.etree.ElementTree as ET
import sys
import argparse
import configparser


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


def run(files, threshold: int, exceptions: [str]) -> int:
    errors = {}
    warnings = {}

    for name, data in files.items():
        decision_coverage = data.decision_coverage()
        statement_coverage = data.statement_coverage()

        if name in exceptions:
            if decision_coverage >= threshold and statement_coverage >= threshold:
                if not name in errors:
                    errors[name] = []
                # error if a file is in exceptions but it meets the requirements
                errors[name].append(
                    f"found in exceptions but it meets the coverage requirements: decision={decision_coverage}%, statement={statement_coverage}%"
                )
            else:
                # warning for exceptions
                warnings[
                    name
                ] = f"decision={decision_coverage}%, statement={statement_coverage}%"

                continue
        else:
            errors[name] = []
            if decision_coverage < threshold:
                errors[name].append(
                    f"decision coverage({decision_coverage}%) must be >= {threshold}%"
                )
            if statement_coverage < threshold:
                errors[name].append(
                    f"statement coverage({statement_coverage}%) must be >= {threshold}%"
                )

            # remove files for which nothing was found
            if len(errors[name]) == 0:
                del errors[name]

    if len(errors) != 0:
        print("Files with errors:")
        for name, entries in sorted(errors.items()):
            print(f"\n{name}")
            for entry in entries:
                print(f"\tERROR: {entry}")

    if len(warnings) != 0:
        print("\nFiles which are ignored because they are added as exceptions:")
        for name, value in sorted(warnings.items()):
            print(f"{name}: {value}")

    return 0 if len(errors) == 0 else 1


class Config:
    def __init__(self, file_threshold: int, overall_threshold: int, exceptions: [str]):
        self.file_threshold = file_threshold
        self.overall_threshold = overall_threshold
        self.exceptions = exceptions


def parse_config(file_path: str, package: str) -> Config:
    conf_parser = configparser.ConfigParser(allow_no_value=True)
    conf_parser.optionxform = str
    conf_parser.read(file_path)

    # collect thresholds
    file_threshold = int(conf_parser[package + ".threshold"]["file"])
    overall_threshold = int(conf_parser[package + ".threshold"]["overall"])

    # collect exceptions
    exceptions = []
    for entry in conf_parser[package + ".exceptions"]:
        exceptions.append(entry.strip())

    return Config(file_threshold, overall_threshold, exceptions)


def main():
    parser = argparse.ArgumentParser(
        formatter_class=argparse.RawDescriptionHelpFormatter,
        description="""Check if coverage is decreased.

Report all files that are under the given threshold.

This script returns:
0 - for success
1 - for errors
""",
    )

    parser.add_argument(
        "report",
        help="specify XML coverage file",
        metavar="report",
        nargs=1,
        type=str,
    )
    parser.add_argument(
        "-s",
        "--source-dir",
        help="specify source directory name(e.g. source, src)",
        type=str,
        required=True,
    )
    parser.add_argument(
        "-p",
        "--package",
        help="specify which package is used",
        type=str,
        required=True,
        choices=["api", "daemon"],
    )
    parser.add_argument(
        "--conf",
        help="specify path to config file",
        type=str,
        required=True,
    )

    args = parser.parse_args()

    args.report = args.report[0]

    config = parse_config(args.conf, args.package)

    files, total = parse_report(args.report, args.source_dir)

    rc = run(files, config.file_threshold, config.exceptions)

    if (
        total.decision_coverage() < config.overall_threshold
        or total.statement_coverage() < config.overall_threshold
    ):
        t = config.overall_threshold
        d = total.decision_coverage()
        s = total.statement_coverage()
        print(
            f"\nERROR: expected overall coverage {t}%, have statement={s}% / decision={d}%"
        )
        rc = 1

    if rc != 0:
        print(
            f"\nHINT: If some of files from above are expected to not reach the required threshold,add them to the [{args.package}.exceptions] section in '{args.conf}' with a comment above them explaining why"
        )

    sys.exit(rc)


if __name__ == "__main__":
    main()
