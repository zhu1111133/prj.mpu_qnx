#!/bin/ksh

# ==============================================================================
# verify_package_md5_qnx.sh
#
# Description:
#   Verifies and corrects file checksums in the /asw/isp_calibration
#   directory. It checks files listed in md5sums.txt and updates them
#   from the package if mismatches are found.
#
# Usage:
#   This script is intended to be run by a launcher script (e.g., pre_run.sh).
#   It must be located in the same directory as the md5sums.txt file.
#
# ==============================================================================

# --- Configuration ---
TARGET_CALIBRATION_DIR="/asw/isp_calibration"
REPORT_FILE="/asw/verification_report.txt"

# --- Pre-run Checks & Setup ---
PACKAGE_ROOT=$( cd "$( dirname "${0}" )" > /dev/null 2>&1 && pwd )
CHECKSUM_FILE="$PACKAGE_ROOT/md5sums.txt"

# Initialize the report file
echo "Verification Report - $(date)" > "$REPORT_FILE"
echo "----------------------------------------" >> "$REPORT_FILE"

if [[ ! -f "$CHECKSUM_FILE" ]]; then
    echo "Error: Checksum file not found at '$CHECKSUM_FILE'." >> "$REPORT_FILE"
    exit 1
fi

# Ensure target directory exists
if [[ ! -d "$TARGET_CALIBRATION_DIR" ]]; then
    echo "Notice: Target directory '$TARGET_CALIBRATION_DIR' not found. Creating it." >> "$REPORT_FILE"
    mkdir -p "$TARGET_CALIBRATION_DIR"
    if [[ $? -ne 0 ]]; then
        echo "FATAL: Failed to create directory '$TARGET_CALIBRATION_DIR'." >> "$REPORT_FILE"
        exit 1
    fi
fi

# --- Main Logic ---
overall_status_ok=true

# 1. Perform MD5 Checksum Verification
# We cd into the target directory to match the relative paths (e.g., ./file.so) in md5sums.txt
echo "MD5 Checksum Verification (Target: $TARGET_CALIBRATION_DIR):" >> "$REPORT_FILE"
verification_output=$( (cd "$TARGET_CALIBRATION_DIR" && md5sum --check "$CHECKSUM_FILE") 2>&1 ) || true
failed_files=$(echo "$verification_output" | grep -E "FAILED|No such file or directory")

# 2. Update files if necessary
if [[ -n "$failed_files" ]]; then
    echo "   - FAILED: The following files need updates:" >> "$REPORT_FILE"
    echo "$failed_files" | sed 's/^/     /' >> "$REPORT_FILE"
    echo "" >> "$REPORT_FILE"
    echo "File Update Log:" >> "$REPORT_FILE"

    # This loop runs for any file that failed the check or was missing
    echo "$failed_files" | sed -e 's/: FAILED.*//' -e 's/: No such file.*//' -e 's/md5sum: //' | sort -u | while read -r rel_path; do
        clean_rel_path=$(echo "$rel_path" | sed 's|^\./||')
        source_file="$PACKAGE_ROOT/$clean_rel_path"
        destination_file="$TARGET_CALIBRATION_DIR/$clean_rel_path"

        if [[ ! -f "$source_file" ]]; then
            echo "   - FAILURE: Source '$source_file' not found." >> "$REPORT_FILE"
            overall_status_ok=false
            continue
        fi

        cp -L "$source_file" "$destination_file"
        if [[ $? -ne 0 ]]; then
            echo "   - FAILURE: Could not copy to '$destination_file'." >> "$REPORT_FILE"
            overall_status_ok=false
        else
            echo "   - SUCCESS: Updated '$destination_file'." >> "$REPORT_FILE"
        fi
    done
else
    echo "   - OK: All file checksums are correct." >> "$REPORT_FILE"
fi

# 3. Final status report
echo "" >> "$REPORT_FILE"
echo "----------------------------------------" >> "$REPORT_FILE"
if [[ "$overall_status_ok" == true ]]; then
    echo "Final Status: All checks and updates completed successfully." >> "$REPORT_FILE"
    exit 0
else
    echo "Final Status: Process completed with one or more errors." >> "$REPORT_FILE"
    exit 1
fi
