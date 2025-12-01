#!/bin/bash

# Copyright (C) 2025 Robert Bosch GmbH.
# The reproduction, distribution and utilization of this file as well
# as the communication of its contents to others without express
# authorization is prohibited. Offenders will be held liable for the
# payment of damages. All rights reserved in the event of the grant of
# a patent, utility model or design.
BUILD_DIR=_build/*

# Parse command line arguments
MODE=${1:-"all"}
FILE_LIST_TXT=${2:-""}

# Set SUMMARY_DIR based on mode
if [ "$MODE" == "pr_change_list" ]; then
    SUMMARY_DIR=_build/coco_summary/pr_changes_report
else
    SUMMARY_DIR=_build/coco_summary
fi

# Validate arguments
if [ "$MODE" != "all" ] && [ "$MODE" != "pr_change_list" ]; then
    echo "Error: Invalid mode '$MODE'. Use 'all' or 'pr_change_list'"
    echo "Usage: $0 [all|pr_change_list] [file_list.txt]"
    exit 1
fi

if [ "$MODE" == "pr_change_list" ] && [ -z "$FILE_LIST_TXT" ]; then
    echo "Error: pr_change_list mode requires a file list argument"
    echo "Usage: $0 pr_change_list <file_list.txt>"
    exit 1
fi

if [ "$MODE" == "pr_change_list" ] && [ ! -f "$FILE_LIST_TXT" ]; then
    echo "Error: File list '$FILE_LIST_TXT' does not exist"
    exit 1
fi

# # Validate build dir exist
# if [ ! -d "$BUILD_DIR" ]; then
#     echo "Error: Build directory '$BUILD_DIR' does not exist"
#     exit 1
# fi

# Create trace files folder and summary reports folder
mkdir -p $SUMMARY_DIR/trace_files
mkdir -p $SUMMARY_DIR/summary_reports/mcdc
mkdir -p $SUMMARY_DIR/summary_reports/c0
mkdir -p $SUMMARY_DIR/summary_reports/c1

# Find and copy .trace files and coco instrumentation database .csmes files
find $BUILD_DIR -type f -name "*.trace" -exec cp -vf -t $SUMMARY_DIR/trace_files {} +
find $BUILD_DIR -type f -name "*.csmes" -exec cp -vf -t $SUMMARY_DIR {} +

# Initialize changed_file_path array from FILE_LIST_TXT if provided
changed_file_path=()
if [ -n "$FILE_LIST_TXT" ] && [ -f "$FILE_LIST_TXT" ]; then
    while IFS= read -r file_path || [ -n "$file_path" ]; do
        # Skip empty lines and comments
        if [ -n "$file_path" ] && [[ ! "$file_path" =~ ^[[:space:]]*# ]]; then
            changed_file_path+=("$file_path")
        fi
    done < "$FILE_LIST_TXT"
fi

SOURCES_TEST=""

# Loop through all *.trace files (original behavior)
for trace_file in $SUMMARY_DIR/trace_files/*.trace; do
    # Extract the sources_under_test variable from the file
    sources_under_test=$(grep -oP 'sources_under_test\s*=\s*\K[^\n]+' "$trace_file")
    # Extract the test_sources variable from the file
    test_sources=$(grep -oP 'test_sources\s*=\s*\K[^\n]+' "$trace_file")

    # Split the sources_under_test string by commas
    IFS=',' read -ra source_paths <<< "$sources_under_test"
    # Split the test_sources string by commas
    IFS=',' read -ra test_paths <<< "$test_sources"
    if [ "$MODE" == "all" ]; then
        for path in "${source_paths[@]}"; do
            echo "Adding path to SOURCES_TEST: $path"
            SOURCES_TEST+=" --include-file-abs-wildcard=*/${path##*/}"
        done
    elif [ "$MODE" == "pr_change_list" ]; then
        for path in "${changed_file_path[@]}"; do
            echo "Searching changed source file: ${path##*/} in trace file: $trace_file"
            filename="${path##*/}"
            filename_without_test="${filename/_test/}"
            # Check if the filename is in test_paths AND filename without "_test" is in source_paths
            if [[ "${test_paths[@]}" =~ "${filename}" ]] && [[ "${source_paths[@]}" =~ "${filename_without_test}" ]]; then
                echo "This is a test script, Adding its source under file to SOURCES_TEST: $filename_without_test"
                SOURCES_TEST+=" --include-file-abs-wildcard=*/${filename_without_test}"
            elif [[ "${source_paths[@]}" =~ "${filename}" ]]; then
                echo "This is a Source file, Adding it to SOURCES_TEST: $filename"
                SOURCES_TEST+=" --include-file-abs-wildcard=*/${filename}"
            fi
        done
    fi
done


# Merge all instrumentation database into one
$Coco_ROOT/bin/cmmerge -v -o $SUMMARY_DIR/summary_coverage.csmes $SUMMARY_DIR/*.csmes

# Generate summary MCDC, Statement (C0) and Decision (C1) .html report
echo "Generate MCDC reports..."
$Coco_ROOT/bin/cmreport --csmes=$SUMMARY_DIR/summary_coverage.csmes --debug --coverage-mcdc \
                        --global-threshold-low-medium=75 --global-threshold-medium-high=75 \
                        --source-threshold-low-medium=75 --source-threshold-medium-high=75 \
                        --function-threshold-low-medium=75 --function-threshold-medium-high=75 \
                        --cobertura=$SUMMARY_DIR/summary_reports/mcdc/coco_mcdc.xml \
                        --cobertura-azure-devops --cobertura-source=. \
                        --exclude-file-abs-wildcard=* \
                        $SOURCES_TEST \
                        --html-single=$SUMMARY_DIR/summary_reports/mcdc/mcdc_index.html

$Coco_ROOT/bin/cmreport --csmes=$SUMMARY_DIR/summary_coverage.csmes --debug --coverage-mcdc \
                        --exclude-file-abs-wildcard=* \
                        $SOURCES_TEST \
                        --csv-excel=$SUMMARY_DIR/summary_reports/mcdc/coco_mcdc.csv

echo "Generate Statement (C0) reports..."
$Coco_ROOT/bin/cmreport --csmes=$SUMMARY_DIR/summary_coverage.csmes --coverage-statement-block  \
                        --global-threshold-low-medium=75 --global-threshold-medium-high=75 \
                        --source-threshold-low-medium=75 --source-threshold-medium-high=75 \
                        --function-threshold-low-medium=75 --function-threshold-medium-high=75 \
                        --cobertura=$SUMMARY_DIR/summary_reports/c0/coco_c0.xml \
                        --cobertura-azure-devops --cobertura-source=. \
                        --exclude-file-abs-wildcard=* \
                        $SOURCES_TEST \
                        --html-single=$SUMMARY_DIR/summary_reports/c0/c0_index.html

$Coco_ROOT/bin/cmreport --csmes=$SUMMARY_DIR/summary_coverage.csmes --debug --coverage-statement-block \
                        --exclude-file-abs-wildcard=* \
                        $SOURCES_TEST \
                        --csv-excel=$SUMMARY_DIR/summary_reports/c0/coco_c0.csv

echo "Generate Decision (C1) reports..."
$Coco_ROOT/bin/cmreport --csmes=$SUMMARY_DIR/summary_coverage.csmes --debug --coverage-decision \
                        --global-threshold-low-medium=75 --global-threshold-medium-high=75 \
                        --source-threshold-low-medium=75 --source-threshold-medium-high=75 \
                        --function-threshold-low-medium=75 --function-threshold-medium-high=75 \
                        --cobertura=$SUMMARY_DIR/summary_reports/c1/coco_c1.xml \
                        --cobertura-azure-devops --cobertura-source=. \
                        --exclude-file-abs-wildcard=* \
                        $SOURCES_TEST \
                        --html-single=$SUMMARY_DIR/summary_reports/c1/c1_index.html

$Coco_ROOT/bin/cmreport --csmes=$SUMMARY_DIR/summary_coverage.csmes --debug --coverage-decision \
                        --exclude-file-abs-wildcard=* \
                        $SOURCES_TEST \
                        --csv-excel=$SUMMARY_DIR/summary_reports/c1/coco_c1.csv
