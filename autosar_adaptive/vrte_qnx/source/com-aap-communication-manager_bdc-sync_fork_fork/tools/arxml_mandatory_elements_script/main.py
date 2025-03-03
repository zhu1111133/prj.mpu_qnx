#! /usr/bin/python3

import os
from pathlib import Path
from add_mandatory_elements import *

def add_mandatory_elements(arxml_file : str):
    try:
        arxml = ArxmlMandatory(arxml_file)
        arxml.add_all()
    except ET.ParseError as e:
        print(f"Error parsing the ARXML file: {e}")
    except FileNotFoundError:
        print(f"File '{arxml_file}' not found.")

if __name__ == "__main__":
    arxml_folder = f"{Path(os.path.abspath(__file__)).parent.parent.parent}/tests/"
    for root, _, files in os.walk(arxml_folder):
        for file in files:
            if file.find(".arxml") != -1 and root.find("ar_20_11") == -1:
                add_mandatory_elements(f"{root}/{file}")


