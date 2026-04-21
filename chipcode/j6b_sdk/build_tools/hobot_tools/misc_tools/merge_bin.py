#!/usr/bin/env python3

import argparse
import os


def merge_bins(file1, file2, output_file):

    with open(file1, 'rb') as f1:
        data1 = f1.read()

    with open(file2, 'rb') as f2:
        data2 = f2.read()

    hr_target_project = os.getenv('HR_TARGET_PROJECT')
    print("HR_TARGET_PROJECT is {}".format(hr_target_project))

    if hr_target_project == "j6p":
        pad = bytes(320 * 1024 - len(data1))
    else:
        pad = bytes(256 * 1024 - len(data1))

    merged_data = data1 + pad + data2

    with open(output_file, 'wb') as f3:
        f3.write(merged_data)

    print(len(data1), len(data1 + pad), len(merged_data), len(data2))


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description='HB spl image generate')
    parser.add_argument('spl_filename', help="input spl.bin")
    parser.add_argument('ddr_filename', help="input ddr.bin")
    parser.add_argument('out_filename', help="output filename")
    args = parser.parse_args()

    if args.spl_filename is not None and args.ddr_filename is not None \
       and args.out_filename is not None:
        merge_bins(args.spl_filename, args.ddr_filename, args.out_filename)
    else:
        parser.print_help()
        exit(-1)
