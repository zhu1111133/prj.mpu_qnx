#!/usr/bin/env python3

__author__ = "Thomas Mikhael"
__copyright__ = "Robert Bosch GmbH, 2024"


import sys
import glob
import os
import os.path

def read_file(filename: str, string_to_find: str =""):
    """
    This function reads a file line by line.
    It searches for the string "====#" indicating the start of a new allocation entry.
    The lines afterwards until the next occurence of that string are then considered for the potential filtered output.
    Duplicates (identical entries) are omitted. 

    Additionally it is possible to filter out entries where a given 'string_to_find' is found in a line.

    Args:
    filename (str): The name of the file to be read.
    string_to_find (str): The string to be searched in each line of the file to filter out the entries.
    """
    output = ""
    with open(filename, 'r') as file:
        str = ""
        header_line = ""
        allocations =[]
        skip = False
        for line in file:
            if "====#" in line:
                if(skip == False):
                    if str not in allocations:
                        allocations.append(str)
                        output = output + header_line + str
                header_line = line
                skip = False
                str = ""
                continue
            # Filter out allocations which contain a certain string
            if (string_to_find and string_to_find in line):
                skip = True
                continue
            str = str + line
    
        if(skip == False):
            if str not in allocations:
                output = output + header_line + str
            
    with open(filename.rstrip(".log") + "_filtered.log", "w") as f:
        f.write(output)
	

def usage():
    '''
    Print usage and exit
    '''
    print("usage: tools/heap_trace/heap_filter.py <filepath/filename> [<filepath/filename>] [<filepath/filename>]")
    print(" example of <filepath/filename> is : ")
    print("   $PRJROOT/_heap/BT_Events_app3_heap_converted.log")
    print("   Note: If you are calling the script from the project root $PRJROOT, then you can omit it in the <filepath>")
    exit(1)

def main():
    '''
    Main function. Filter out all the duplicates for all the given files as CLI arguments.
    '''
    files = sys.argv[1:]
    if len(files) < 1:
        usage()

    for file in files:
        if not os.path.isfile(file):
            print("cannot open log file " + file)
            exit(2)

        read_file(file)


# If file is executed as a script.
if __name__ == '__main__':
    main()
