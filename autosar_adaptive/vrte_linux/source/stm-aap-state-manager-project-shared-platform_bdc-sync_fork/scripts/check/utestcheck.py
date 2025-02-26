#!/usr/bin/env python3

'''
(C) 2018-2020 Robert Bosch GmbH.
The reproduction, distribution and utilization of this file as
well as the communication of its contents to others without express
authorization is prohibited. Offenders will be held liable for the
payment of damages. All rights reserved in the event of the grant
of a patent, utility model or design.
'''

import glob
import os
import re
import subprocess
import sys

__author__ = 'VRTE STM Team'
__copyright__ = 'Copyright 2018-2020, Robert Bosch GmbH'

class bcolors:
    FINE = '\033[92m'       # Green
    FIXED = '\033[95m'      # Magenta
    WARNING = '\033[93m'    # Yellow
    ERRONEOUS = '\033[91m'  # Red
    SPACE = '\033[96m'      # Grey
    ENDC = '\033[0m'

def list_sources():
    ret = []

    # Get list of files in this repository.
    result = subprocess.run(['git', 'ls-files'], stdout=subprocess.PIPE)
    for f in str(result.stdout).split('\\n'):
        if f.endswith('.c') or f.endswith('.cpp'):
            # Filter out sources in tests/ subfolder as those do not need to be tested.
            if not f.startswith('tests/'):
                ret.append(f)
                #print(f)

    return ret

def list_tested_sources():
    ret = []

    for f in glob.glob('tests/VRTE_UT/**/CMakeLists.txt', recursive=True):
        with open(f, 'r') as f:
            lines = f.readlines()
            for idx, line in enumerate(lines):
                line = line.strip()
                if line.startswith('${PROJECT_SOURCE_DIR}/'):
                    if line.endswith('.cpp') or line.endswith('.c'):
                        ret.append(line.replace('${PROJECT_SOURCE_DIR}/', ''))

    return ret

if __name__ == '__main__':
    os.chdir(os.path.dirname(__file__) + '/../..') # change to base directory
    os.system("") # to enable colored outputs on Windows

    # Get list of all source files compiled into a unit test.
    tested = set(list_tested_sources())

    # Get list of all source files (.c, .cpp) in revision control.
    sources = list_sources()

    # Check if every source file is compiled to at least one unit test.
    allTested = True
    for s in sources:
        if s.endswith('main.cpp'):
            continue

        # We do not test generated sources
        if '/src-gen/' in s:
            continue

        # We do not test example apps
        if s.startswith('extras/apps'):
            continue

        if not s in tested:
            allTested = False
            print('[' + bcolors.WARNING + 'WARNING' + bcolors.ENDC + '] No unit test found for ' + s)

    # We return successfully regardless of allTested, as the output is onyl considered a warning.
