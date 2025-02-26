#!/usr/bin/env python3

import os
import argparse
import xml.etree.ElementTree as ET
import configparser
import sys


# determines if a source file should be ignored or not
# it will be ignored if it is found as is in the list of exceptions
# or if it starts with one of the exceptions
def should_ignore(exceptions, source_file):
    if source_file in exceptions:
        return True
    for e in exceptions:
        if source_file.startswith(e):
            return True
    return False


# collect all source files(i.e. *.cpp) from given source directory
def collect_source_files(source_dir, exceptions):
    source_files = []

    for root, dirs, files in os.walk(source_dir):
        for item in files:
            if item.endswith(".cpp"):
                source_file = os.path.join(root, item)
                if should_ignore(exceptions, source_file):
                    continue
                source_files.append(source_file)

    return source_files


def collect_files_from_report(report_file, source_dir):
    tree = ET.parse(report_file)
    root = tree.getroot()

    files = []

    for file in root.findall("file"):
        name = file.get("name")

        # strip pipeline specific prefix
        pos = name.find(source_dir)
        assert pos != -1
        name = name[pos:]

        if name.endswith(".cpp"):
            files.append(name)

    return files


def get_uncovered_files(source_files, files_from_report):
    files = []
    for src_file in source_files:
        if src_file not in files_from_report:
            files.append(src_file)
    return files


class Config:
    def __init__(self, dirs: [str], exceptions: [str]):
        self.dirs = dirs
        self.exceptions = exceptions


def parse_config(file_path: str, package: str) -> Config:
    conf_parser = configparser.ConfigParser(allow_no_value=True)
    conf_parser.optionxform = str
    conf_parser.read(file_path)

    # collect exceptions
    dirs = []
    for entry in conf_parser[package + ".dirs"]:
        dirs.append(entry.strip())

    # collect exceptions
    exceptions = []
    for entry in conf_parser[package + ".exceptions"]:
        exceptions.append(entry.strip())

    return Config(dirs, exceptions)


def main():
    parser = argparse.ArgumentParser(
        description="Discover source files not covered by unit tests."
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
        help="specify source directory name",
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

    source_files = []

    for d in config.dirs:
        source_files.extend(collect_source_files(d, config.exceptions))

    files_from_report = collect_files_from_report(args.report, args.source_dir)

    uncovered_files = get_uncovered_files(source_files, files_from_report)

    if not len(uncovered_files) == 0:
        uncovered_files.sort()
        for e in uncovered_files:
            print(e)
        print(
            f"\nHINT: If some of files from above are expected to be uncovered, add them to the [{args.package}.exceptions] section in '{args.conf}' with a comment above them explaining why"
        )
        sys.exit(1)


if __name__ == "__main__":
    main()
