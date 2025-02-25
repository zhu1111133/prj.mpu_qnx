#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""Generate QAC report summary group by components"""

import os
import argparse
import pandas as pd
import logging


def get_parser():
    parser = argparse.ArgumentParser(
        description="Generate QAC report summary by components"
    )
    parser.add_argument("--input_file", help="The qacli-view csv path", required=True)
    parser.add_argument("--output_file", help="Path of the result file", required=True)

    return parser.parse_args()


def generate_components_summary(input_file_path, output_file_path):
    """Generate QAC report summary group by components"""
    SEVERITY_NAME = {
        0: "Severity 0",
        1: "Severity 1",
        2: "Severity 2",
        3: "Severity 3",
        4: "Severity 4",
        5: "Severity 5",
        6: "Severity 6",
        7: "Severity 7",
        8: "Severity 8",
        9: "Severity 9",
    }

    orgin_data = pd.read_csv(input_file_path, low_memory=False)

    logging.info(f'Generate summary report group by "Team"')
    if orgin_data.empty:
        components_summary = pd.DataFrame([0], index=pd.Index(["Total"], name="Team"), columns=pd.Index(["Total"], name="Severity"))
    else:
        # generate summary group by "Team"
        components_summary = pd.pivot_table(
            orgin_data,
            values=["Filename"],
            index=["Team"],
            columns=["Severity"],
            fill_value=0,
            aggfunc="count",
            margins=True,
            margins_name="Total",
        )
        # format table
        components_summary.columns = components_summary.columns.get_level_values("Severity")
        components_summary.rename(columns=SEVERITY_NAME, inplace=True)

    logging.info(f"Save summary report into {output_file_path}")
    os.makedirs(os.path.dirname(output_file_path), exist_ok=True)
    components_summary.to_csv(output_file_path)


def main():
    logging.basicConfig(
        format="[%(asctime)s - %(levelname)s] %(message)s",
        level=logging.INFO,
    )
    args = get_parser()
    input_file_path = os.path.abspath(args.input_file)
    output_file_path = os.path.abspath(args.output_file)

    generate_components_summary(input_file_path, output_file_path)


if __name__ == "__main__":
    main()
