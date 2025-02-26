#!/bin/bash

# exit when any command fails
set -e

cwd=$(pwd)


# Build incrementally..
# rm -rf "$cwd/_doc/doxygen"
# rm -rf "$cwd/_build_doc"
mkdir -p "$cwd/_doc/doxygen"

doxygen Doxyfile

# Build sphinx html.
sphinx-build -b html -j auto "$cwd" _build_doc
