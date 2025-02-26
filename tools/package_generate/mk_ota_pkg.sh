#!/bin/bash

# Function to display usage
usage() {
    echo "Usage: $0 <delta|full> <sourcePkgPath> <targetPkgPath> <upgradePkgPath> <shPath>"
    exit 1
}

# Check if the correct number of arguments are provided
if [ "$#" -ne 5 ]; then
    usage
fi

# Assign the input arguments to variables
command=$1
sourcePkgPath=$2
targetPkgPath=$3
upgradePkgPath=$4
parentDirPath=$(dir $upgradePkgPath)
shPath=$5

# Check if the command is 'full' or 'delta'
if [ "$command" != "full" ] && [ "$command" != "delta" ]; then
    echo "Error: Invalid command. It should be 'delta' or 'full'."
    exit 1
fi

# Check if sourcePkgPath exists
if [ ! -f "$sourcePkgPath" ]; then
    echo "Error: Source package path '$sourcePkgPath' does not exist."
    exit 1
fi

# Check if targetPkgPath exists
if [ ! -f "$targetPkgPath" ]; then
    echo "Error: Target package path '$targetPkgPath' does not exist."
    exit 1
fi

# Check if shPath exists
if [ ! -d "$shPath" ]; then
    echo "Error: Script path '$shPath' does not exist."
    exit 1
fi

# Check if delta_pkg_generate exists in shPath
deltaPkgGenerate="$shPath/delta_pkg_generate"
if [ ! -f "$deltaPkgGenerate" ]; then
    echo "Error: delta_pkg_generate not found in '$shPath'."
    exit 1
fi

# Run delta_pkg_generate with -h option
"$deltaPkgGenerate" -h

# Create parentDirPath directory if it doesn't exist
if [ ! -d "$parentDirPath" ]; then
    mkdir -p "$parentDirPath"
fi

# Create a temp directory inside shPath for the output
outputDir="temp"
mkdir -p "$outputDir"

# Call the delta_pkg_generate script with the provided paths
if [ "$command" = "delta" ]; then
    "$deltaPkgGenerate" -A "$sourcePkgPath" -B "$targetPkgPath" -O "$outputDir"
elif [ "$command" = "full" ]; then
    echo "Error: 'full' command is not supported."
    exit 1
fi

# Check if the delta_pkg_generate script executed successfully
if [ $? -ne 0 ]; then
    echo "Error: delta_pkg_generate script failed."
    exit 1
fi

# Copy the update.zip file to the specified upgradePkgPath
if [ -f "$outputDir/delta_update.zip" ]; then
    mv "$outputDir/delta_update.zip" "$upgradePkgPath"
else
    echo "Error: delta_update.zip not found in the output directory."
    exit 1
fi

# Clean up temp directory
rm -rf "$outputDir"

echo "Upgrade package and scripts generated successfully."
