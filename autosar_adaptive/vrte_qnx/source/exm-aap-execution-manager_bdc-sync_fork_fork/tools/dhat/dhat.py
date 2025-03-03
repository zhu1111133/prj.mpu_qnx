#!/usr/bin/env python3

import argparse
import json
import sys


def main():
    parser = argparse.ArgumentParser(
        formatter_class=argparse.RawDescriptionHelpFormatter,
        description="""Generate a report with all allocations recorded in the given DHAT output file.
""",
    )

    parser.add_argument(
        "report",
        help="specify DHAT output file",
        metavar="dhat_out_file",
        nargs=1,
        type=str,
    )

    args = parser.parse_args()

    args.report = args.report[0]

    data = None
    with open(args.report, "r") as f:
        data = json.load(f)

    if data["dhatFileVersion"] != 1:
        print("error: unsupported version")
        sys.exit(1)

    print("-" * 80)
    print("command:", data["cmd"])
    print("-" * 80)

    points = data["aps"]

    total_allocated = 0
    for point in points:
        total_allocated += point["tb"]

    print(f"Total allocated bytes: {total_allocated:,}")


if __name__ == "__main__":
    main()
