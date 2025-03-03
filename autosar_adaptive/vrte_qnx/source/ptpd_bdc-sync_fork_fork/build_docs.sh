#!/bin/sh
#==============================================================================================
# C O P Y R I G H T
#----------------------------------------------------------------------------------------------
# (c) [2020-2024] ETAS GmbH and Robert Bosch GmbH. All rights reserved.
#
# The reproduction, distribution and utilization of this file as well as the
# communication of its contents to others without express authorization is
# prohibited. Offenders will be held liable for the payment of damages. All
# rights reserved in the event of the grant of a patent, utility model or
# design.
#==============================================================================================
set -eu

# Clean up old stuff
rm -rf _doc
mkdir -p  _doc

# Execute Doxygen
doxygen Doxyfile

# Build sphinx needs
sphinx-build -j auto -b needs . _doc/needs -d _doc_cache

# Build sphinx html
sphinx-build -j auto -b html . _doc/html -w _doc/sphinx_warnings.log -d _doc_cache
