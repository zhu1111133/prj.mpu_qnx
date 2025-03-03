#!/bin/bash
#==============================================================================
# C O P Y R I G H T
#------------------------------------------------------------------------------
# Copyright (c) 2018-2021 by Robert Bosch GmbH. All rights reserved.
#
# This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
#==============================================================================
echo "Run $0 (date: `date`, user: `whoami`, node: `hostname`)"

# exit when any command fails
set -e

cwd=$(pwd)

# build doxygen xml
mkdir -p "$cwd/_doc/doxygen/"
doxygen Doxyfile

# generate detail designs for subcomponents
python3 scripts/do_gen_detail_design.py

# Build sphinx html.
# Note: '-W' will stop the build and return an error on warning.
sphinx-build -b html . build
