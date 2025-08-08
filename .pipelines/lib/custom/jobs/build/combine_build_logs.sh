#!/bin/bash

# combine_build_logs.sh - Combine all .log files from a directory into one file

# Check if correct number of arguments provided
if [ $# -ne 2 ]; then
    echo "Usage: $0 <input_directory> <output_file>"
    echo "  input_directory: Directory containing .log files to combine"
    echo "  output_file: Path to the combined output log file"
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

# Initialize the output file (empty it if it exists)
> "$OUTPUT_FILE"

# Find and process all .log files
LOG_COUNT=0
echo "Searching for .log files in: $INPUT_DIR"

find "$INPUT_DIR" -type f -name "*.log" | while read -r log_file; do
    echo "Processing file: $log_file"
    
    # Add file content to combined log
    cat "$log_file" >> "$OUTPUT_FILE"
    
    # Add separator between files
    echo -e "\n================================ End of $(basename "$log_file") ================================\n" >> "$OUTPUT_FILE"
    
    LOG_COUNT=$((LOG_COUNT + 1))
done

# Get the actual count (since the while loop runs in a subshell)
ACTUAL_COUNT=$(find "$INPUT_DIR" -type f -name "*.log" | wc -l)

if [ "$ACTUAL_COUNT" -eq 0 ]; then
    echo "Warning: No .log files found in $INPUT_DIR"
    echo "# No log files found in $INPUT_DIR" > "$OUTPUT_FILE"
else
    echo "Successfully combined $ACTUAL_COUNT log files into: $OUTPUT_FILE"
    
    # Add summary to the beginning of the file
    TEMP_FILE=$(mktemp)
    echo "# Combined Build Log File" > "$TEMP_FILE"
    echo "# Generated on: $(date)" >> "$TEMP_FILE"
    echo "# Source directory: $INPUT_DIR" >> "$TEMP_FILE"
    echo "# Number of files combined: $ACTUAL_COUNT" >> "$TEMP_FILE"
    echo "# ========================================" >> "$TEMP_FILE"
    echo "" >> "$TEMP_FILE"
    cat "$OUTPUT_FILE" >> "$TEMP_FILE"
    mv "$TEMP_FILE" "$OUTPUT_FILE"
    
    # Display file size
    FILE_SIZE=$(du -h "$OUTPUT_FILE" | cut -f1)
    echo "Combined log file size: $FILE_SIZE"
fi