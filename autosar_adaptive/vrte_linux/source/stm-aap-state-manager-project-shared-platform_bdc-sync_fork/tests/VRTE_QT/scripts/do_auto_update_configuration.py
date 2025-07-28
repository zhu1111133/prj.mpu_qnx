#!/usr/bin/env python3
#**********************************************************************************************************************
#*                                                                                                                    *
#* COPYRIGHT RESERVED, Robert Bosch GmbH, 2022. All rights reserved.                                                  *
#* The reproduction, distribution and utilization of this document as well as the communication of its contents to    *
#* others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.     *
#* All rights reserved in the event of the grant of a patent, utility model or design.                                *
#*                                                                                                                    *
#**********************************************************************************************************************
import os
import argparse
import shutil
import git

def remove_carriage_return(repo_path:str):
    # Open the repository
    repo = git.Repo(repo_path)
    # Get a list of unstaged files
    unstaged_files = [item.a_path for item in repo.index.diff(None)]
    for file in unstaged_files:
        with open(file, 'r') as f:
            file_contents = f.read()
        # Remove the  characters from the string
        file_contents = file_contents.replace('', '')
        # Open the file for writing
        with open(file, 'w') as f:
            f.write(file_contents)

parser = argparse.ArgumentParser()
parser.add_argument('--path_configuration_generator', type=str, default='.')
parser.add_argument('--path_testing_configuration', type=str, default='.')

# Parse the command-line arguments
args = parser.parse_args()
path_configuration_generator=args.path_configuration_generator
path_testing_configuration=args.path_testing_configuration

configuration_generator_files = []
# Use the walk() function to iterate over all files and directories in the base directory and its subdirectories
for root, directories, files in os.walk(path_configuration_generator):
    files = [f for f in files if os.path.isfile(os.path.join(root, f))]
    for file in files:
        configuration_generator_files.append(os.path.join(root, file))

for root, directories, files in os.walk(path_testing_configuration):
    files = [f for f in files if os.path.isfile(os.path.join(root, f))]
    for file in files:
        for f in configuration_generator_files:
            if file in f:
                directory = os.path.dirname(os.path.join(root, file))
                shutil.copy(f, directory)
                break

remove_carriage_return(os.getcwd())
