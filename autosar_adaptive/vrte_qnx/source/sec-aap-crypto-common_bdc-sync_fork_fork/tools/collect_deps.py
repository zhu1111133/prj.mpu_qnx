#!/usr/bin/python3

import configparser
import os
import shutil
import re


# collect all lib and bin dirs from conan build info file
parser = configparser.ConfigParser(allow_no_value=True)
parser.optionxform = str
parser.read("conanbuildinfo.txt")

lib_dirs = parser["libdirs"]
bin_dirs = parser["bindirs"]

dst = "_deps"
lib_dst = os.path.join(dst, "lib")
bin_dst = os.path.join(dst, "bin")

shutil.rmtree(dst, ignore_errors=True)
os.makedirs(dst, exist_ok=True)
os.makedirs(lib_dst, exist_ok=True)
os.makedirs(bin_dst, exist_ok=True)

# pattern for all so libs
pattern = re.compile(".*\\.so.*")

# copy all libs found
for lib_dir in lib_dirs:
    for root, dirs, files in os.walk(lib_dir):
        for item in files:
            if pattern.match(item):
                filepath = os.path.join(root, item)
                os.makedirs(os.path.dirname(filepath), exist_ok=True)
                shutil.copy2(
                    filepath,
                    os.path.join(lib_dst, os.path.relpath(filepath, lib_dir)),
                    follow_symlinks=True,
                )


# copy all bins found
for bin_dir in bin_dirs:
    for root, dirs, files in os.walk(bin_dir):
        for item in files:
            filepath = os.path.join(root, item)
            os.makedirs(os.path.dirname(filepath), exist_ok=True)
            shutil.copy2(
                filepath,
                os.path.join(bin_dst, os.path.relpath(filepath, bin_dir)),
                follow_symlinks=True,
            )
