#!/bin/bash
set -e 

# --- Define Paths ---
BUILD_DIR="build_output"
IMG_FILE="plant_mode_entry.img"
IMG_PATH="${BUILD_DIR}/${IMG_FILE}" 
PYTHON_SCRIPT="tools/package_generate/generate_img.py"

echo "--- Setting up output directory: ${BUILD_DIR} ---"
mkdir -p ${BUILD_DIR}

# --- Generation Step ---

echo "--- Generating 32KB plant_mode_entry.img ---"

# Execute the python script, directing the output to the IMG_PATH
python3 ${PYTHON_SCRIPT} --output ${IMG_PATH}

# --- Verification Step ---
if [ -f "${IMG_PATH}" ]; then
    echo "Successfully generated image at ${IMG_PATH}"
    cp "${IMG_PATH}" "${PRODUCT_IMAGE_DIR}/"
else
    echo "Error: Image file not found!"
    exit 1
fi
