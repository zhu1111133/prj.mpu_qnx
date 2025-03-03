#!/bin/bash

# exit when any command fails
set -e

cwd=$(pwd)

mkdir -p "$cwd/_doc/doxygen"
mkdir -p "$cwd/_doc/doxygen/html"

doxygen Doxyfile

# Build sphinx html.
sphinx-build -b html -j auto "$cwd" _doc
