####################################################################################################
# \file
#
# \brief  Filter file compile_commands.json for all strings which were found in 'diff.txt'
#         and overwrite source file.
#         The strings in diff.txt have to be separated by <newline>
#         To generate a diff.txt either write it manually or generate it from a git diff.
#
#         Example for git diff (substitute base and compare commit hash to two existing commit hashes):
#         git diff --name-only <<base commit hash>> << commit hash of PullRequest>> > diff.txt
#
# \copyright  (c) 2023 Robert Bosch GmbH. All rights reserved.
####################################################################################################
#!/usr/bin/python
import json

def filter_for_diff_txt():
    """
    Read 'compile_commands.json'
    Read 'diff.txt'
    Filter for all strings in diff.txt
    Overwrite 'compile_commands.json'

    """
    # load 'compile_commands.json'
    with open('compile_commands.json', 'r') as f:
        data = json.load(f)

    list_of_sub_strings = []

    with open('diff.txt') as f:
        list_of_sub_strings = [line.rstrip('\n') for line in f]

    filtered_data = []

    for sub_string in list_of_sub_strings:
        filtered_data_temp = [item for item in data if sub_string in item['file']]
        filtered_data += filtered_data_temp

    # overwrite 'compile_commands.json'
    with open('compile_commands.json', 'w') as f:
        json.dump(filtered_data, f, indent=4, sort_keys=True)

if __name__ == '__main__':
    filter_for_diff_txt()
