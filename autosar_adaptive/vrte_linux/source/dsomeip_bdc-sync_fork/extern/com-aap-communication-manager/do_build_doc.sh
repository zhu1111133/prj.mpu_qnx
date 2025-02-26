#!/bin/bash

# exit when any command fails
set -e

cwd=$(pwd)

#pytest_to_rst=./tests/BTs_DSOMEIP/script_convert_py_to_rst/dia_convert_to_rst.py
#find ./tests/BTs_DSOMEIP/ \
#     -type f -path "*/scapy/FS?/*" \
#     -name "test_*.py" \
#     -exec python3 "${pytest_to_rst}" {} \;

# Build incrementally..
# rm -rf "$cwd/_doc/doxygen"
# rm -rf "$cwd/_build_doc"
mkdir -p "$cwd/_doc/doxygen"

doxygen Doxyfile

# Build sphinx html.
sphinx-build -b html -j auto "$cwd" _build_doc
