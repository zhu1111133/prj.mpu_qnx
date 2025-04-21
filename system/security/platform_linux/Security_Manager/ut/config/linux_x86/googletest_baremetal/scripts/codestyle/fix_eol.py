# =============================================================================
#  C O P Y R I G H T
# -----------------------------------------------------------------------------
#  Copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
#
#  This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
#  distribution is an offensive act against international law and may be
#  prosecuted under federal law. Its content is company confidential.
# =============================================================================
# Author(s): 	EXTERNAL Vladislav Tsendrovskii
# ----------------------------------------------------------------------------

from operator import mod
import sys
import os
import fnmatch
import argparse


def list_files(root_dir, patterns):
    files_lf = []
    files_crlf = []
    for root, _, files in os.walk(root_dir):
        for filename in files:
            fname = os.path.join(root, filename)
            if not os.path.isfile(fname):
                continue

            for pattern, type in patterns:
                if fnmatch.fnmatch(filename, pattern):
                    if type == "LF":
                        files_lf.append(fname)
                    elif type == "CRLF":
                        files_crlf.append(fname)
    return files_lf, files_crlf


def fix_eol_symbols_lf(fname, check_only):
    with open(fname, "rb") as f:
        data = f.read()
    fixed_data = data.replace(b"\r", b"")

    if not check_only:
        if fixed_data != data:
            with open(fname, "wb") as f:
                f.write(fixed_data)
            return True

    return fixed_data != data


if __name__ == "__main__":

    parser = argparse.ArgumentParser(prog="fix_eol", description="Fix EOL: CRLF to LF")
    parser.add_argument("root", action="store")
    parser.add_argument("-e", "--extensions", action="store")
    parser.add_argument("-c", "--check", action="store_true")

    args = parser.parse_args(sys.argv[1:])

    root_dir = args.root
    extensions_file = args.extensions
    check_only = args.check

    with open(extensions_file) as f:
        lines = f.readlines()

    patterns = []

    for line in lines:
        parts = line.split(" ")
        if "text" not in parts:
            continue

        pattern = parts[0]
        if "eol=lf" in line:
            patterns.append((pattern, "LF"))
        elif "eol=crlf" in line:
            patterns.append((pattern, "CRLF"))

    print("Root dir = %s" % root_dir)

    files_lf, files_crlf = list_files(root_dir, patterns)
    failed = False
    for file in files_lf:
        print("Processing file: %s" % file)
        modified = fix_eol_symbols_lf(file, check_only)
        if modified:
            print("File %s has EOL problem" % file)
            if check_only:
                failed = True
    # TODO: handle CRLF files
    if failed:
        sys.exit(1)
