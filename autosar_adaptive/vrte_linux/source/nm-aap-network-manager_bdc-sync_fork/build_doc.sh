#!/bin/bash

# exit when any command fails
set -e

cwd=$(pwd)

rm -rf "$cwd/_doc/doxygen"
rm -rf "$cwd/_build_doc"
mkdir -p "$cwd/_doc/doxygen"

doxygen Doxyfile

# Build sphinx html.
sphinx-build -b html "$cwd" _build_doc

