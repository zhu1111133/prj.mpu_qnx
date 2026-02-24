#!/bin/bash

# Copyright (C) 2025 Robert Bosch GmbH.
# The reproduction, distribution and utilization of this file as well
# as the communication of its contents to others without express
# authorization is prohibited. Offenders will be held liable for the
# payment of damages. All rights reserved in the event of the grant of
# a patent, utility model or design.

# Usage: ./prepend_spaces.sh <input_file> <output_file>

input="$1"
output="$2"

if [[ -z "$input" || -z "$output" ]]; then
    echo "Usage: $0 <input_file> <output_file>"
    exit 1
fi

while IFS= read -r line; do
    printf "    %s\n" "$line"
done < "$input" > "$output"
