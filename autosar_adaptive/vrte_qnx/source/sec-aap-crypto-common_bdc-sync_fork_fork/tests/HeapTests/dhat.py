#!/usr/bin/env python3

import argparse
import json
import sys


def parse_ignore_file(file_path: str):
    ignore_list = []
    with open(file_path, "r") as f:
        for line in f.readlines():
            line = line.strip()
            if line == "":
                continue
            if line.startswith("#"):
                continue
            ignore_list.append(line)
    return ignore_list


def should_ignore(ignore_list, frames, pp_frames) -> bool:
    for kw in ignore_list:
        for frame in pp_frames:
            symbol = frames[frame].split(": ")[1]
            if kw in symbol:
                return True
    return False


def main():
    parser = argparse.ArgumentParser(
        formatter_class=argparse.RawDescriptionHelpFormatter,
        description="""Generate a report with all allocations recorded in the given DHAT output file.

Specific allocations can be ignored by using a ignore file.

An ignore file contains keywords(e.g. my_function) which will be searched in the
frame stack of all allocations.
If the frame stack of an allocation contains one of the keywords, that allocation
will not be added to the generated report.
""",
    )

    parser.add_argument(
        "report",
        help="specify DHAT output file",
        metavar="dhat_out_file",
        nargs=1,
        type=str,
    )
    parser.add_argument(
        "-i",
        "--ignore",
        help="specify path to ignore file",
        type=str,
    )

    args = parser.parse_args()

    args.report = args.report[0]

    ignore_list = []
    if args.ignore is not None:
        ignore_list = parse_ignore_file(args.ignore)

    data = None
    with open(args.report, "r") as f:
        data = json.load(f)

    if data["dhatFileVersion"] != 2:
        print("error: unsupported version")
        sys.exit(1)

    print("-" * 80)
    print("command:", data["cmd"])
    print("-" * 80)

    points = data["pps"]
    frames = data["ftbl"]

    count = 0
    for point in points:
        if should_ignore(ignore_list, frames, point["fs"]):
            continue

        count += 1

        print("=" * 80)
        print(
            " " * 10,
            f"Allocation #{count}:",
            point["tb"],
            "bytes in",
            point["tbk"],
            "blocks",
        )
        print("=" * 80)

        for frame in reversed(point["fs"]):
            print(frames[frame].split(": ")[1])

        print("")

    print("-" * 80)
    print("total:", count)
    print("-" * 80)


if __name__ == "__main__":
    main()
