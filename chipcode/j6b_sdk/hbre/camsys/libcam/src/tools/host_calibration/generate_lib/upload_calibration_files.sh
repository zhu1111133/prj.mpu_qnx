#!/bin/bash
# Exit immediately if a command exits with a non-zero status
set -e

# --- Color Definitions ---
C_RESET='\033[0m'
C_RED='\033[0;31m'
C_GREEN='\033[0;32m'
C_YELLOW='\033[0;33m'
C_CYAN='\033[0;36m'
C_BOLD='\033[1m'

# --- Configuration ---
ARTIFACTORY_BASE_URL_OUT="https://artifactory-02.boschdevcloud.com/artifactory/mpc4-generic-develop-local/prj.mpu_qnx/isp_configs"
ARCHIVE_NAME="conan_package.tgz"
DEFAULT_VERSION="0.0.1"
MD5_FILE="md5sums.txt"
DOWNLOAD_TEMP_FILE="latest_package_temp.tgz"

# --- 1. Version Control & .SO File Sync ---
echo -e "${C_CYAN}Checking for existing versions in Artifactory...${C_RESET}"
LATEST_VERSION=$(curl --silent --netrc "${ARTIFACTORY_BASE_URL_OUT}/" | \
    grep -Eo '[0-9]+\.[0-9]+\.[0-9]+/' | \
    sed 's|/||' | \
    sort -V | \
    tail -n1)

if [ -z "$LATEST_VERSION" ]; then
    echo -e "${C_YELLOW}No existing version found. Using default: $DEFAULT_VERSION${C_RESET}"
    NEW_VERSION="$DEFAULT_VERSION"
else
    echo -e "${C_GREEN}Found latest version: $LATEST_VERSION${C_RESET}"
    IFS='.' read -r major minor patch <<< "$LATEST_VERSION"
    patch=$((patch + 1))
    NEW_VERSION="${major}.${minor}.${patch}"
    echo -e "${C_GREEN}Incremented to new version: $NEW_VERSION${C_RESET}"

    # --- Sync .so files ---
    echo -e "${C_CYAN}Downloading latest package ($LATEST_VERSION) to sync missing .so files...${C_RESET}"
    LATEST_ARCHIVE_URL="${ARTIFACTORY_BASE_URL_OUT}/${LATEST_VERSION}/${ARCHIVE_NAME}"

    # Download the latest package
    curl --silent --netrc -o "$DOWNLOAD_TEMP_FILE" "$LATEST_ARCHIVE_URL"

    # Check if download was successful (file exists and has size)
    if [ ! -s "$DOWNLOAD_TEMP_FILE" ]; then
        echo -e "${C_BOLD}${C_RED}ERROR: Failed to download latest package from $LATEST_ARCHIVE_URL${C_RESET}"
        echo -e "${C_RED}This could be a network error or the file is missing.${C_RESET}"
        rm -f "$DOWNLOAD_TEMP_FILE"
        exit 1
    else
        echo -e "${C_GREEN}Download complete. Checking for existing .so files...${C_RESET}"

        # Check if archive contains any .so files BEFORE trying to extract
        # This prevents 'tar' from erroring if no files match the wildcard
        if tar -tvf "$DOWNLOAD_TEMP_FILE" 2>/dev/null | grep -q "\.so$"; then
            echo -e "${C_GREEN}Found .so files in archive. Extracting...${C_RESET}"
            tar -xzvf "$DOWNLOAD_TEMP_FILE" --wildcards "*.so"
        else
            echo -e "${C_YELLOW}No .so files found in archive. Skipping extraction.${C_RESET}"
        fi

        rm -f "$DOWNLOAD_TEMP_FILE"
        echo -e "${C_GREEN}Sync complete.${C_RESET}"
    fi
fi

NEW_VERSION_DIR="$NEW_VERSION"
echo -e "${C_CYAN}New version directory will be: ${C_BOLD}$NEW_VERSION_DIR${C_RESET}"
echo -e "${C_CYAN}-----------------------------------${C_RESET}"

# --- 2. File Discovery and MD5 Generation ---
echo -e "${C_CYAN}Searching for files to package...${C_RESET}"

FILES_TO_ARCHIVE=()
HAS_ERRORS=0

# Check for mandatory files
MANDATORY_FILES=("BUILD.bazel" "verify_package_md5_qnx.ksh")
for f in "${MANDATORY_FILES[@]}"; do
    if [ ! -f "$f" ]; then
        echo -e "${C_BOLD}${C_RED}ERROR: Mandatory file not found: $f${C_RESET}"
        HAS_ERRORS=1
    else
        echo -e "${C_GREEN}Found mandatory file: $f${C_RESET}"
        FILES_TO_ARCHIVE+=("$f")
    fi
done

if [ "$HAS_ERRORS" -eq 1 ]; then
    echo -e "${C_BOLD}${C_RED}Errors encountered. Halting before packaging.${C_RESET}"
    exit 1
fi

# Find all .so files (synced old ones + locally built new ones)
echo -e "${C_CYAN}Searching for .so files (excluding 'test.so')...${C_RESET}"
mapfile -d '' -t SO_FILES < <(find . -type f -name "*.so" ! -name "test.so" -print0)

# Create or clear md5sums.txt
> "$MD5_FILE"

if [ ${#SO_FILES[@]} -eq 0 ]; then
    echo -e "${C_YELLOW}Warning: No .so files found (or all were excluded).${C_RESET}"
    echo -e "${C_YELLOW}$MD5_FILE will be empty.${C_RESET}"
else
    echo -e "${C_GREEN}Found ${#SO_FILES[@]} .so file(s).${C_RESET}"
    FILES_TO_ARCHIVE+=("${SO_FILES[@]}")

    echo -e "${C_CYAN}Generating $MD5_FILE from .so files...${C_RESET}"
    printf "%s\0" "${SO_FILES[@]}" | xargs -0 md5sum > "$MD5_FILE"
    echo -e "${C_GREEN}$MD5_FILE generated.${C_RESET}"
fi

# Always add md5sums.txt to the archive list
FILES_TO_ARCHIVE+=("$MD5_FILE")

# --- 3. Create the compressed archive ---
echo -e "${C_CYAN}-----------------------------------${C_RESET}"
echo -e "${C_BOLD}${C_CYAN}Creating archive: $ARCHIVE_NAME${C_RESET}"

# Use transform to remove leading './' from paths
printf "%s\0" "${FILES_TO_ARCHIVE[@]}" | tar -czvf "$ARCHIVE_NAME" --null --files-from - --transform='s|^\./||'

if [ $? -ne 0 ]; then
    echo -e "${C_BOLD}${C_RED}ERROR: Failed to create tgz archive.${C_RESET}"
    exit 1
fi
echo -e "${C_GREEN}Archive created successfully.${C_RESET}"

# --- 4. Move archive to versioned directory ---
mkdir -p "$NEW_VERSION_DIR"
mv "$ARCHIVE_NAME" "$NEW_VERSION_DIR/"
echo -e "${C_GREEN}Moved $ARCHIVE_NAME to $NEW_VERSION_DIR/${C_RESET}"
sha256sum "${NEW_VERSION_DIR}/${ARCHIVE_NAME}"

# --- 5. Upload the archive ---
echo -e "${C_CYAN}-----------------------------------${C_RESET}"
FILE_PATH_TO_UPLOAD="${NEW_VERSION_DIR}/${ARCHIVE_NAME}"
echo -e "${C_CYAN}--- Processing: $FILE_PATH_TO_UPLOAD ---${C_RESET}"

ARTIFACTORY_URL_OUT="${ARTIFACTORY_BASE_URL_OUT}/${NEW_VERSION_DIR}/${ARCHIVE_NAME}"

echo -e "${C_CYAN}Uploading: $ARCHIVE_NAME${C_RESET}"
echo -e "${C_CYAN}Target URL: $ARTIFACTORY_URL_OUT${C_RESET}"

ARCHIVE_HASH=$(md5sum "${FILE_PATH_TO_UPLOAD}" | awk '{print $1}')
echo -e "${C_CYAN}MD5: $ARCHIVE_HASH${C_RESET}"

STATUS_CODE_EXIST=$(curl -o /dev/null --silent --head --write-out '%{http_code}' --netrc $ARTIFACTORY_URL_OUT)
if [[ "$STATUS_CODE_EXIST" == "200" ]]; then
    echo -e "${C_YELLOW}File already exists in artifactory! Skipping upload.${C_RESET}"
elif [[ "$STATUS_CODE_EXIST" != "404" ]]; then
    echo -e "${C_BOLD}${C_RED}ERROR checking if file exists! HTTP Status: $STATUS_CODE_EXIST${C_RESET}"
    exit 1
else
    echo -e "${C_BOLD}${C_CYAN}Uploading to $ARTIFACTORY_URL_OUT${C_RESET}"
    RESPONSE_UPLOAD=$(curl --silent --write-out '\n%{http_code}' --netrc --upload-file $FILE_PATH_TO_UPLOAD -H "X-Checksum-Md5: ${ARCHIVE_HASH}" $ARTIFACTORY_URL_OUT)
    STATUS_CODE=$(echo "$RESPONSE_UPLOAD" | tail -n1)

    if [[ "$STATUS_CODE" == "201" ]]; then
        echo -e "${C_BOLD}${C_GREEN}Archive uploaded successfully!${C_RESET}"
    else
        echo -e "${C_BOLD}${C_RED}ERROR: Unexpected response uploading archive! $RESPONSE_UPLOAD${C_RESET}"
        exit 1
    fi
fi

# --- 6. Cleanup ---
echo -e "${C_CYAN}-----------------------------------${C_RESET}"
echo -e "${C_CYAN}Cleaning up local files...${C_RESET}"
rm -f "$MD5_FILE"
rm -rf "$NEW_VERSION_DIR"
rm -f "$DOWNLOAD_TEMP_FILE" # Ensure temp file is gone
echo -e "${C_GREEN}Cleanup complete.${C_RESET}"

echo -e "${C_BOLD}${C_GREEN}All operations completed successfully.${C_RESET}"
exit 0