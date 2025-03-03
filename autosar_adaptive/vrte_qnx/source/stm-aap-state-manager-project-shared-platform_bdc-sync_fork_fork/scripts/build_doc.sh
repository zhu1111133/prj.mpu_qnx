#!/bin/bash
#==============================================================================
# C O P Y R I G H T
#------------------------------------------------------------------------------
# Copyright (c) 2018-2023 by Robert Bosch GmbH. All rights reserved.
#
# This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
#==============================================================================
echo "Run $0 (date: `date`, user: `whoami`, node: `hostname`)"

# exit when any command fails
set -e

sphinx_docker_version=2.1.2

cwd=$(pwd)

# build doxygen xml
mkdir -p "$cwd/_doc/doxygen/"
doxygen Doxyfile

# generate detail designs for subcomponents
python3 scripts/do_gen_detail_design.py

# Build sphinx html.
# Note: '-W' will stop the build and return an error on warning.
docker run --rm -it --user $(id -u) -v $(pwd)/_tools/process/docs-conf:/conf -v $(pwd):/sphinxneeds cloudia5customerdtr.azurecr.io/vrte-build-images/sphinxneeds:${sphinx_docker_version} sphinx-build -b html . build
