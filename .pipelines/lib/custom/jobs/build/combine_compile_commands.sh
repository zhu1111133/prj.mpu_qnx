#!/bin/bash

# Script to combine all compile_commands.json files from a directory into one file
# Usage: ./combine_compile_commands.sh <input_directory> <output_file>

set -euo pipefail

# Check if correct number of arguments provided
if [ $# -ne 2 ]; then
    echo "Usage: $0 <input_directory> <output_file>"
    echo "Example: $0 /path/to/packages /path/to/compile_commands_combined.json"
    exit 1
fi

INPUT_DIR="$1"
OUTPUT_FILE="$2"

# Validate input directory exists
if [ ! -d "$INPUT_DIR" ]; then
    echo "Error: Input directory '$INPUT_DIR' does not exist"
    exit 1
fi

# Create output directory if it doesn't exist
OUTPUT_DIR=$(dirname "$OUTPUT_FILE")
if [ ! -d "$OUTPUT_DIR" ]; then
    echo "Creating output directory: $OUTPUT_DIR"
    mkdir -p "$OUTPUT_DIR"
fi

echo "Searching for compile_commands.json files in: $INPUT_DIR"

# Find all compile_commands.json files
mapfile -t JSON_FILES < <(find "$INPUT_DIR" -name "compile_commands.json" -type f)

if [ ${#JSON_FILES[@]} -eq 0 ]; then
    echo "No compile_commands.json files found in $INPUT_DIR"
    exit 
fi

echo "Found ${#JSON_FILES[@]} compile_commands.json files:"
for file in "${JSON_FILES[@]}"; do
    echo "  - $file"
done

echo "Combining files into: $OUTPUT_FILE"

# Use jq to combine all JSON arrays into one
if command -v jq >/dev/null 2>&1; then
    jq -s 'add' "${JSON_FILES[@]}" > "$OUTPUT_FILE"
    echo "Successfully combined ${#JSON_FILES[@]} files into $OUTPUT_FILE"
else
    echo "Error: jq command not found. Please install jq to combine JSON files."
    exit 1
fi

# Verify the output file was created and is valid JSON
if [ -f "$OUTPUT_FILE" ]; then
    if jq empty "$OUTPUT_FILE" >/dev/null 2>&1; then
        FILE_SIZE=$(stat -f%z "$OUTPUT_FILE" 2>/dev/null || stat -c%s "$OUTPUT_FILE" 2>/dev/null || echo "unknown")
        ENTRY_COUNT=$(jq length "$OUTPUT_FILE" 2>/dev/null || echo "unknown")
        echo "Output file created successfully:"
        echo "  - File: $OUTPUT_FILE"
        echo "  - Size: $FILE_SIZE bytes"
        echo "  - Entries: $ENTRY_COUNT compilation commands"
    else
        echo "Error: Output file created but contains invalid JSON"
        exit 1
    fi
else
    echo "Error: Failed to create output file"
    exit 1
fi
