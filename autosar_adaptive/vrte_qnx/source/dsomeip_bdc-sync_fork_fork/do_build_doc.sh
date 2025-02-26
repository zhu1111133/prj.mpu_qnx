#!/bin/bash

# exit when any command fails
set -e

cwd=$(pwd)


# Build incrementally..
# rm -rf "$cwd/_doc/doxygen"
# rm -rf "$cwd/_build_doc"
mkdir -p "$cwd/_doc/doxygen"

# In order to link to the test results in the document, the test results must exist in the _bt_reports directory.
# Therefore, copy the TC8 test results to _bt_reports.
if [ -s "$cwd/_test_reports/_TC8_reports/TC8_scapy_report.html" ]; then

    if [ ! -d "$cwd/_test_reports/_bt_reports" ]; then
        mkdir "$cwd/_test_reports/_bt_reports"
    fi
    cp "$cwd/_test_reports/_TC8_reports/"*.xml "$cwd/_test_reports/_bt_reports"
    cp "$cwd/_test_reports/_TC8_reports/"*.html "$cwd/_test_reports/_bt_reports"
fi

doxygen Doxyfile

# Build sphinx html.
sphinx-build -b html -j auto "$cwd" _build_doc
