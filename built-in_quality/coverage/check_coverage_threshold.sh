#!/bin/bash
# Copyright (C) 2025 Robert Bosch GmbH.
# The reproduction, distribution and utilization of this file as well
# as the communication of its contents to others without express
# authorization is prohibited. Offenders will be held liable for the
# payment of damages. All rights reserved in the event of the grant of
# a patent, utility model or design.

# check_coverage_threshold: Check if Cobertura XML branch-rate meets threshold
# Usage: check_coverage_threshold <cobertura-xml-file> <threshold-percent> <coverage-type>

set -e

if [ "$#" -ne 3 ]; then
    echo "Usage: $0 <cobertura-xml-file> <threshold-percentage> <coverage-type>"
    exit 2
fi

XML_FILE="$1"
THRESHOLD="$2"
COVERAGE_TYPE="$3"

if [ ! -f "$XML_FILE" ]; then
    echo "Error: File '$XML_FILE' not found."
    exit 2
fi

# Extract branch-rate from Cobertura XML (assumes attribute on <coverage> root)
BRANCH_RATE=$(grep -oP 'branch-rate="\K[0-9.]+(?=")' "$XML_FILE" | head -n1)

if [ -z "$BRANCH_RATE" ]; then
    echo "Error: Could not find branch-rate in $XML_FILE."
    exit 2
fi

# Convert to percentage
BRANCH_RATE_PERCENT=$(awk "BEGIN { printf(\"%.2f\", $BRANCH_RATE * 100) }")

# Compare with threshold using awk for floating point comparison
IS_BELOW_THRESHOLD=$(awk "BEGIN { print ($BRANCH_RATE_PERCENT < $THRESHOLD) ? 1 : 0 }")

if [ "$IS_BELOW_THRESHOLD" -eq 1 ]; then
    echo "$COVERAGE_TYPE coverage is lower than threshold ($BRANCH_RATE_PERCENT% < $THRESHOLD%)"
    echo "Please check coverage report and improve coverage."
    exit 1
else
    echo "$COVERAGE_TYPE coverage meets or exceeds threshold ($BRANCH_RATE_PERCENT% >= $THRESHOLD%)"
    exit 0
fi
