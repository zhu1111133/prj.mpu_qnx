#!/bin/bash

# Copyright (C) 2025 Robert Bosch GmbH.
# The reproduction, distribution and utilization of this file as well
# as the communication of its contents to others without express
# authorization is prohibited. Offenders will be held liable for the
# payment of damages. All rights reserved in the event of the grant of
# a patent, utility model or design.

set -e          # Exit on error
set -o pipefail # Exit on pipe error

# Check if swq-utac-tools is installed
swq-utac-tools -v || echo "swq-utac-tools is not installed or installed unsuccessfully." >&2

UT_REPORT_DIR=build/*/test_output/**
OUTPUT_DIR=build/splunk_reports

mkdir -p $OUTPUT_DIR/unittest/xmls
mkdir -p $OUTPUT_DIR/coverage

# Copy unittest .xml reports to create .csv reports
find $UT_REPORT_DIR -type f -name "*.xml" -exec cp -vf -t $OUTPUT_DIR/unittest/xmls {} +

# Format coverage mcdc report
swq-utac-tools -d -m .std_tools_config/coverage/coverage_splunk_mcdc_config.json

# Format coverage c0 report
swq-utac-tools -d -m .std_tools_config/coverage/coverage_splunk_c0_config.json

# Format coverage c1 report
swq-utac-tools -d -m .std_tools_config/coverage/coverage_splunk_c1_config.json

# Format unittest report
swq-utac-tools -d -g .std_tools_config/unittest/unittest_splunk_config.json
