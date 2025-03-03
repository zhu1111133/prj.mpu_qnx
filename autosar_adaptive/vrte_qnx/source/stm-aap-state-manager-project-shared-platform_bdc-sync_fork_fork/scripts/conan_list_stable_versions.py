#!/usr/bin/env python3

# =============================================================================
#  C O P Y R I G H T
# -----------------------------------------------------------------------------
#  Copyright (c) 2022-2024 by Robert Bosch GmbH. All rights reserved.
#
#  This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
#  distribution is an offensive act against international law and may be
#  prosecuted under federal law. Its content is company confidential.
# =============================================================================
#
# Usage : conan_list_stable_versions.py <conanfile>
#
# Read from the argument <conanfile> and list all stable versions that are relevant.
#
# =============================================================================

import os
import sys

# startstring for required library, used also to get lines where dependend libs are defined

START_SEARCHSTRING = "self.requires(f\""

# endstring for required library

END_SEARCHSTRING = "/"

# check for given file to parse

if len(sys.argv) != 2:
    print(f'usage : ', sys.argv[0], '<conanfile>')
    sys.exit()

try:
    with open(sys.argv[1], 'r') as file:
        for line in file.readlines():
            # parse each line
            if START_SEARCHSTRING in line:
                # find start position of the library name
                start_position = line.find(START_SEARCHSTRING) + len(START_SEARCHSTRING)
                # end of the library name
                end_position = line.find(END_SEARCHSTRING)
                # build the library name for system call
                libname = line[start_position : end_position]
                # build up command, "sort" and "uniq" to remove duplcates in the output
                bashCommand = "conan search " + libname + " -r all | grep stable | sort | uniq"
                # ask conan for stable versions
                ret_value = os.system(bashCommand.strip())
                if ret_value != 0:
                    # handle error, also handles CTRL-C
                    print(f"Error. \"{bashCommand}\" returned {ret_value}")
                    sys.exit()

except:
    print(f'cannot open file "{sys.argv[1]}"')
