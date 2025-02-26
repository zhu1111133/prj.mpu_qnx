#!/bin/bash

# exit when any command fails
set -e

cwd=$(pwd)

mkdir -p "$cwd/_doc/doxygen"
mkdir -p "$cwd/_doc/doxygen/html"

# Run doxygen
docker run --rm -it --user $(id -u) -v $(pwd):/sphinxneeds cloudia5customerdtr.azurecr.io/vrte-build-images/sphinxneeds:2.1.1 doxygen Doxyfile

# Build sphinx html.
docker run --rm -it --user $(id -u) -v $(pwd)/_tools/process/docs-conf:/conf -v $(pwd):/sphinxneeds cloudia5customerdtr.azurecr.io/vrte-build-images/sphinxneeds:2.1.1 sphinx-build -b html . _doc
