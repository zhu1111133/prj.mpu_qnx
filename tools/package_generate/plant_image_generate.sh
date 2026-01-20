#!/bin/bash
set -e # Exit immediately if a command exits with a non-zero status.

# --- Define Paths ---
BUILD_DIR="build_output"
IMG_FILE="plant_mode_entry.img"
# Define the path where the final image should end up
IMG_PATH="${BUILD_DIR}/${IMG_FILE}" 
# Define the path to your generation script relative to the current dir
PYTHON_SCRIPT="tools/package_generate/generate_img.py"

# --- Setup Output Directory ---
echo "--- Setting up output directory: ${BUILD_DIR} ---"
mkdir -p ${BUILD_DIR}

# --- Generation Step ---

echo "--- Generating 32MB plant_mode_entry.img ---"

# Execute the python script, directing the output to the IMG_PATH
python3 ${PYTHON_SCRIPT} --output ${IMG_PATH}

# --- Verification Step ---
if [ -f "${IMG_PATH}" ]; then
    echo "Successfully generated image at ${IMG_PATH}"
else
    echo "Error: Image file not found!"
    exit 1
fi
