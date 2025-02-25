#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""qac_view utils"""

import os
import argparse
import pandas as pd
import logging


def get_parser():
    parser = argparse.ArgumentParser(description="Merge QAC view data")
    parser.add_argument(
        "--input_file",
        help="The qacli-view csv path. This option can be specified multiple times",
        action="append",
        required=True,
    )
    parser.add_argument("--merged_file", help="Path of the merged file", required=False)
    parser.add_argument(
        "--filtered_file", help="Path of the filtered file", required=False
    )

    return parser.parse_args()


def merge_data(input_file_path_list, output_file_path):
    """Merge multiple files into one"""
    logging.info(f"Merge {input_file_path_list} into {output_file_path}")

    merged_data = pd.concat(
        [pd.read_csv(file_path, low_memory=False) for file_path in input_file_path_list]
    )

    merged_data = _filter_duplicate(merged_data)

    logging.info(f"Save merged data into {output_file_path}")
    os.makedirs(os.path.dirname(output_file_path), exist_ok=True)
    merged_data.to_csv(output_file_path, index=False)


def _filter_duplicate(orgin_data):
    """Remove duplicate items"""
    filtered_data = orgin_data.drop_duplicates()
    return filtered_data


def _filter_suppression(orgin_data):
    """Filter QAC view by \"Suppression type bitmask\" """
    filtered_data = orgin_data[orgin_data["Suppression type bitmask"] == 0]
    return filtered_data


def filter_data(input_file_path, output_file_path):
    """Filter QAC view data"""
    logging.info(f"Filter data from {input_file_path}")

    orgin_data = pd.read_csv(input_file_path, low_memory=False)
    filtered_data = orgin_data

    # Remove duplicate items
    logging.info(f"Remove duplicate items")
    filtered_data = _filter_duplicate(filtered_data)

    # Filter "Suppression type bitmask"
    try:
        logging.info(f"Remove suppressed items")
        filtered_data = _filter_suppression(filtered_data)
    except:
        pass

    logging.info(f"Save filtered data into {output_file_path}")
    os.makedirs(os.path.dirname(output_file_path), exist_ok=True)
    filtered_data.to_csv(output_file_path, index=False)


def main():
    logging.basicConfig(
        format="[%(asctime)s - %(levelname)s] %(message)s",
        level=logging.INFO,
    )
    args = get_parser()
    input_file_path_list = [os.path.abspath(file_name) for file_name in args.input_file]

    # Merge report
    if args.merged_file:
        merged_output_file_path = os.path.abspath(args.merged_file)
        merge_data(input_file_path_list, merged_output_file_path)
        filtered_input_file_path = merged_output_file_path
    else:
        filtered_input_file_path = input_file_path_list[0]

    # Filter report
    if args.filtered_file:
        filtered_output_file_path = os.path.abspath(args.filtered_file)
        filter_data(filtered_input_file_path, filtered_output_file_path)


if __name__ == "__main__":
    main()

