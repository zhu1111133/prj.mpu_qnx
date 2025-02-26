#!/usr/bin/python
# -*- coding: utf-8 -*-

""" This script converts unit test function headers from old 'ALM-Style' to a new better human readable format.
    Example:
       old format:
       ///<dt>Description</dt><dd>Test start() fail_MicroCoreIsNullptr </dd>
       ///<dt>Expected result</dt><dd>MicroCore is nullptr</dd>
       
       converted format:
       /// Description:
       ///    Test start() fail_MicroCoreIsNullptr
       ///
       /// Expected result:
       ///    MicroCore is nullptr

    Usage:
       For converting a single file:
          python change_header_format.py <filename.cpp>
       
       For converting a complete folder:
          python change_header_format.py <foldername>
"""

import re
import pathlib
import sys

# evaluate argument 1
folder_path = pathlib.Path(sys.argv[1])

# decide if one file or a complete folder shall be converted
if folder_path.suffix == '.cpp':
    cppFiles = [folder_path]
else:
    cppFiles = folder_path.glob('**/*.cpp')

# loop over file list
for p in cppFiles:
    print(p)
    with open(p, "r", encoding='utf-8') as file:
        buffer = []
        f = file.readlines()
        i = 0
        skipped_line = False
        for line in f:
            if skipped_line:
                skipped_line = False
                i += 1
                continue
            
            if re.match(r".*<.+dt\s*>.*</.+dt\s*>.*", line):
                items = re.findall(r".*<(.+)dt\s*>.*</(.+)dt\s*>.*", line)[0]
                for item in items:
                    line = line.replace(item, "")


            if re.match(r".*<\s*dt\s*>.*<\s*/dt\s*>.*", line):
                type_tag = re.findall(r".*<\s*dt\s*>(.*)<\s*/dt\s*>.*", line)[0].strip()
                description_tag = ""
                if re.match(r".*(<\s*dd\s*>)?.*<\s*/dd\s*>.*", line):
                    if re.match(r".*<\s*/dt\s*><\s*dd\s*>.*<\s*/dd\s*>.*", line):
                        description_tag = re.findall(r".*<\s*dd\s*>(.*)<\s*/dd\s*>.*", line)[0].strip()
                    elif re.match(r".*<\s*/dt\s*>.*<\s*dd\s*>.*", line):
                        description_tag = re.findall(r".*<\s*/dt\s*>(.*)<\s*dd\s*>.*", line)[0].strip()
                    elif re.match(r".*<\s*/dt\s*>.*<\s*/dd\s*>.*", line):
                        description_tag = re.findall(r".*<\s*/dt\s*>(.*)<\s*/dd\s*>.*", line)[0].strip()
                    
                elif re.match(r".*<\s*dd\s*>.*", line) and re.match(r".*<.*<\s*/dd\s*>.*", f[i+1]):
                    description_tag = re.findall(r".*<\s*dd\s*>(.*)", line)[0].strip() + "\n///    " + re.findall(r".*<(.*)<\s*/dd\s*>.*", f[i+1])[0].strip()
                    skipped_line = True

                if re.match(r".*<\s*dt\s*>.*<\s*/dt\s*>.*", f[i+1]):
                    buffer.append("/// " + type_tag + ":\n///    " + description_tag + "\n///\n")
                else:
                    buffer.append("/// " + type_tag + ":\n///    " + description_tag + "\n")
            else:
                buffer.append(line)
            i += 1

    with open(p, "w", encoding="utf-8") as file:
        file.write("".join(buffer))