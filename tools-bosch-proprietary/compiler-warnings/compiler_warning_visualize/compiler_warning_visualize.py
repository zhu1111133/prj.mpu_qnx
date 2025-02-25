#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""compiler warning visualize"""

from bs4 import BeautifulSoup
import re
import pandas as pd
import os
import matplotlib.pyplot as plt


def parser_warning_data(index_date, file_path):
    """parser 'StatsRows' from html"""
    html_document = BeautifulSoup(open(file_path), "html.parser")
    # parser StatsHeader
    statsheader_pattern = re.compile(r"const StatsHeader = \[(.*?)\];", re.S)
    statsheader_content = html_document.head.find(
        "script", string=statsheader_pattern
    ).string
    statsheader = statsheader_pattern.search(statsheader_content).group(1)
    statsheader = [d.strip("\n").strip('"') for d in statsheader.split(",")][:-1]
    header_pattern = re.compile(r"<.*>(.*)<.*>")
    header = []
    for h in statsheader:
        h1 = header_pattern.search(h)
        if h1:
            header.append(h1.group(1))
        else:
            header.append(h)
    #  parser StatsRows
    statsrows_pattern = re.compile(r"const StatsRows = (.*?);", re.S)
    statsrows_content = html_document.head.find(
        "script", string=statsrows_pattern
    ).string
    statsrows = statsrows_pattern.search(statsrows_content).group(1)
    oneline_pattern = re.compile(r"^\[(.*)\],$", re.M)
    data = []
    for s in oneline_pattern.findall(statsrows):
        result = [d.strip().strip("'") for d in s.split(",")]
        data.append(result)

    pd_data = pd.DataFrame([data[-1]], index=[index_date], columns=header)

    return pd_data


def get_all_warning_data():
    """get all warning data from data directory"""
    all_data = pd.DataFrame(
        columns=[
            "Module",
            "Component",
            "Owner",
            "Prio1",
            "Prio2",
            "Prio3",
            "Not Prioritized",
            "TOTAL",
        ]
    )
    data_root = "data"
    data_root_path = os.path.join(os.path.dirname(os.path.abspath(__file__)), data_root)
    for file_name in os.listdir(data_root_path):
        date_pattern = re.compile("(202\d{9})CST")
        file_date = date_pattern.search(file_name)
        if file_date:
            file_path = os.path.join(data_root_path, file_name)
            data = parser_warning_data(file_date.group(1), file_path)
            all_data = pd.concat([all_data, data])
    all_data = all_data.fillna(0)
    all_data["Prio1"] = all_data["Prio1"].astype(int)
    all_data["Prio2"] = all_data["Prio2"].astype(int)
    all_data["Prio3"] = all_data["Prio3"].astype(int)
    all_data["Not Prioritized"] = all_data["Not Prioritized"].astype(int)
    all_data["TOTAL"] = all_data["TOTAL"].astype(int)
    all_data = all_data.sort_index(ascending=True)

    return all_data


def visualize(data):
    """visualize"""
    data.plot()
    plt.legend(loc="upper right")
    plt.savefig("line_plot.jpg")
    plt.show()


def main():
    all_data = get_all_warning_data()
    visualize(all_data)


if __name__ == "__main__":
    main()
