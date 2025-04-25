#!/bin/bash

# Function to display usage
usage() {
    echo "Usage: $0 -v <version>"
    echo "Options:"
    echo "  -v <version>    Version number for the package"
    exit 1
}

# Parse options
while getopts "v:" opt; do
    case $opt in
        v)
            version="$OPTARG"
            ;;
        \?)
            echo "Invalid option: -$OPTARG" >&2
            usage
            ;;
    esac
done

# Check if version is provided
if [ -z "$version" ]; then
    echo "Error: Version number is missing."
    usage
fi

# Create a temporary directory
tempDir="adcc_bosch_package_generate_tools"
mkdir -p "$tempDir" || { echo "Error: Failed to create temporary directory."; exit 1; }

# Copy mk_ota_pkg.sh and delta_pkg_generate to the temporary directory
cp mk_ota_pkg.sh "$tempDir"/ || { echo "Error: Failed to copy mk_ota_pkg.sh."; exit 1; }
cp delta_pkg_generate "$tempDir"/ || { echo "Error: Failed to copy delta_pkg_generate."; exit 1; }

# Change directory to the temporary directory
cd "$tempDir" || { echo "Error: Failed to change directory to $tempDir."; exit 1; }



# Compress the contents of the temporary directory into adcc_bosch_delta_package_generate_tools_<version>.zip
zip -r "../adcc_bosch_delta_package_generate_tools_$version.zip" ./* || { echo "Error: Failed to compress files."; exit 1; }

# Return to the original directory
cd - > /dev/null

# Remove the temporary directory
rm -rf "$tempDir"

echo "adcc_bosch_delta_package_generate_tools_$version.zip created successfully."
