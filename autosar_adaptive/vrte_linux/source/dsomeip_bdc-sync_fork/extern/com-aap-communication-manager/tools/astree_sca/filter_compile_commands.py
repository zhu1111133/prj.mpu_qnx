# @copyright : 2022 Robert Bosch GmbH. All rights reserved.
"""
Script to filter the compile_commands.json file for files to be considered for SCA.
"""

import json

COMPILE_COMMANDS_JSON_PATH : str = "_build/compile_commands.json"
sca_files = []
file_set = set()

with open(COMPILE_COMMANDS_JSON_PATH) as ifile:
    tmp = json.load(ifile)
    for item in tmp:
        file_path = item["file"]
        if "/_build/tests/" in file_path or "/tests/" not in file_path:
            if file_path in file_set:
                print(f"WARN: Skipping file already in set: {file_path}")
                continue
            file_set.add(file_path)
            sca_files.append(item)

with open("_build/compile_commands_sca.json", "w") as ofile:
    ofile.write(json.dumps(sca_files, indent=4))
