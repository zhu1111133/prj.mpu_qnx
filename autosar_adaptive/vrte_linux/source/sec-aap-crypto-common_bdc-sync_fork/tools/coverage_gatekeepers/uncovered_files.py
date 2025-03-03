#!/usr/bin/env python3

import os
import argparse
import sys
import xml.etree.ElementTree as ET


# determines if a source file should be ignored or not
# it will be ignored if it is found as is in the list of excludes
# or if it starts with one of the excludes
def should_ignore(excludes, source_file):
    if source_file in excludes:
        return True
    for e in excludes:
        if source_file.startswith(e):
            return True
    return False


# collect files/paths which should ignore based on the given exclude file
def collect_excludes(exclude_file):
    excludes = []

    if exclude_file is not None:
        with open(exclude_file, "r") as f:
            for line in f:
                line = line.strip()
                # ignore empty lines and comments
                if line and not line.startswith("#"):
                    excludes.append(line.strip())

    return excludes


# collect all source files(i.e. *.cpp) from given source directory
def collect_source_files(source_dir, excludes):
    source_files = []

    source_dir_base = os.path.basename(source_dir)

    for root, dirs, files in os.walk(source_dir):
        for item in files:
            if item.endswith(".cpp"):
                f = os.path.join(root, item)
                i = f.find(source_dir_base)
                source_file = f[i:]  # remove prefix
                if should_ignore(excludes, source_file):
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


def main():
    parser = argparse.ArgumentParser(
        description="Discover source files not covered by unit tests."
    )

    parser.add_argument(
        "-r",
        "--coverage-report",
        help="specify path to CTC XML coverage report",
        type=str,
        required=True,
    )
    parser.add_argument(
        "-s",
        "--source-dir",
        help="specify source directory name",
        type=str,
        required=True,
    )
    parser.add_argument(
        "-e",
        "--exclude-file",
        help="specify file which contains filepaths/prefix paths to exclude, one per line",
        type=str,
    )

    args = parser.parse_args()

    excludes = collect_excludes(args.exclude_file)

    source_files = collect_source_files(args.source_dir, excludes)

    files_from_report = collect_files_from_report(args.coverage_report, args.source_dir)

    uncovered_files = get_uncovered_files(source_files, files_from_report)

    uncovered_files.sort()

    if not len(uncovered_files) == 0:
        for e in uncovered_files:
            print(e)
        sys.exit(1)


if __name__ == "__main__":
    main()
