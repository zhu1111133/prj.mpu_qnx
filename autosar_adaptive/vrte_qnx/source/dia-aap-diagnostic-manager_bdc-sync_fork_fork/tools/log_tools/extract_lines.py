#!/usr/bin/env python

# This Python script is a command-line utility that reads a file,
# searches for lines containing a specific text snippet, and writes those lines
# to one or two output files. If a second snippet is provided, the script switches
# to writing to the second output file whenever it encounters a line containing this
# second snippet.
#
# @copyright 2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
import argparse
import logging

def extract_lines(file_path, snippet, switch_snippet=None, output_file1=None, output_file2=None):
    switch = False
    try:
        with open(file_path, 'r') as file, open(output_file1, 'w') as output1:
            if output_file2:
                output2 = open(output_file2, 'w')
            else:
                output2 = None
            for line in file:
                if snippet in line:
                    # Cut all characters in front of the text snippet
                    line = line[line.index(snippet):]
                    # Write to the appropriate output file
                    if switch_snippet and switch_snippet in line:
                        switch = True
                    if switch and output2:
                        output2.write(line)
                    else:
                        output1.write(line)
            if output2:
                output2.close()
        logging.info(f"Successfully processed {file_path} with snippet '{snippet}' and switch_snippet '{switch_snippet}'. Written to {output_file1} and {output_file2}.")
    except Exception as e:
        logging.error(f"Error occurred while processing {file_path} with snippet '{snippet}' and switch_snippet '{switch_snippet}'.", exc_info=True)

if __name__ == "__main__":
    logging.basicConfig(level=logging.INFO, format='%(asctime)s - %(levelname)s - %(message)s')
    parser = argparse.ArgumentParser(description='Extract lines containing a specific snippet from a file.')
    parser.add_argument('file_path', help='The path to the file to read from.')
    parser.add_argument('snippet', help='The text snippet to search for.')
    parser.add_argument('output_file1', help='The first file to write the matching lines to.')
    parser.add_argument('--switch_snippet', help='The text snippet to switch output files.', default=None)
    parser.add_argument('--output_file2', help='The second file to write the remaining lines to.', default=None)
    args = parser.parse_args()

    logging.info(f"Given parameters: file_path={args.file_path}, snippet={args.snippet}, switch_snippet={args.switch_snippet}, output_file1={args.output_file1}, output_file2={args.output_file2}")
    extract_lines(args.file_path, args.snippet, args.switch_snippet, args.output_file1, args.output_file2)