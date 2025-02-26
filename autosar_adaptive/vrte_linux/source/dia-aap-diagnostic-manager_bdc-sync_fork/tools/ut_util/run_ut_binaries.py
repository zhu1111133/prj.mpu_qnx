""" unit test utility for linux environment """
########################################################################################################################
# \file
#
# \brief Script for running all UTs from folder _build/bin as whole binary in Linux environment.
#
# Execute all unit tests in folder '_build/bin' that are executable files larger than 10kB.
# Write the output and error messages of each test to a separate output file.
#
# After all tests have been executed, search the output files for failed tests and print the corresponding lines to
# the console. If all tests pass successfully, print a message indicating so.
#
# Hints:
# - The 10kB were chosen to filter out the generated 1Kb scripts, each of which starts a UT with gtest_filter
#   for a single class.
# - The script works only in a Linux environment, but not in a QNX environment.
#
# \copyright  (c) 2023 Robert Bosch GmbH. All rights reserved.
########################################################################################################################
import os

folder_path = './_build/bin'
output_file_extension = '.txt'


def execute_all_uts():
    """
    Execute all unit tests that are executable files larger than 10kB in the specified folder_path.
    Write the output and error messages of each test to a separate output file.
    """
    # Search the directory for all executable files that are larger than 10kB
    executable_files = [f for f in os.listdir(folder_path) if os.path.isfile(os.path.join(folder_path, f)) and os.access(os.path.join(folder_path, f), os.X_OK) and os.path.getsize(os.path.join(folder_path, f)) > 10000]

    # Execute each executable file one by one and write output and error messages to a separate text file
    for i, file in enumerate(executable_files):
        file_path = os.path.join(folder_path, file)
        output_file_path = os.path.join(folder_path, file + output_file_extension)
        with open(output_file_path, 'w') as output_file:
            output_file.write(f"=== Output for {file} ===\n\n")
            os.system(f"{file_path} >> {output_file_path} 2>&1")
            output_file.write("\n\n")
        progress = (i+1) / len(executable_files)
        percent = round(progress * 100)
        bar_length = 50
        num_bars = int(progress * bar_length)
        bar = '[' + '=' * num_bars + ' ' * (bar_length - num_bars) + ']'
        print(f"{percent}% {bar}", end="\r", flush=True)

    print("\nFinished!")


def search_failed_tests():
    """
    Search for failed unit tests in the output files and print the corresponding lines to the console.
    """
    failed_tests = []
    for file in os.listdir(folder_path):
        if file.endswith(output_file_extension):
            output_file_path = os.path.join(folder_path, file)
            with open(output_file_path, 'r') as output_file:
                lines = output_file.readlines()
                header_output_done = False
                listed_below_found = False
                for line in lines:
                    if 'listed below:' in line:
                        listed_below_found = True
                    if (listed_below_found == False) and ('[  FAILED  ]' in line) or (': Failure' in line) or ('SIGSEGV' in line ) or ('segmentation fault' in line):
                        if not header_output_done:
                            file_string = file[:-len(output_file_extension)]
                            failed_tests.append(file_string)
                            print()
                            print(file_string,':')
                            header_output_done = True
                        print(line.strip())
    if len(failed_tests) > 0:
        print("\nThe following tests failed:")
        for test in failed_tests:
            print('\t',test)
    else:
        print("All tests passed successfully.")


if __name__ == '__main__':
    execute_all_uts()
    search_failed_tests()
