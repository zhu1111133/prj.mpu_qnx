#!/bin/bash
# update binary images for QEMU target
SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
DEPLOY_PATH="$HOME/mnt/ws/chipcode/j6b_sdk/out/debug-qnx-64/target/deploy"
echo "Checking if deploy path exists: $DEPLOY_PATH"
if [ ! -d "$DEPLOY_PATH" ]; then
    echo "Deploy path '$DEPLOY_PATH' does not exist. Downloading QEMU image..."
    
    IMAGE_URL="https://artifactory-02.boschdevcloud.com/artifactory/rbadas-shared-generic-dev-local/viper/mpc4/deployments/ET_etna_2/QEMU_MPC4_FVG4_TRIM_1.3.0.tar.gz"
    IMAGE_NAME="QEMU_MPC4_FVG4_TRIM_1.3.0.tar.gz"
    OUTPUT_DIR="$SCRIPT_DIR/output"
    DOWNLOAD_PATH="$OUTPUT_DIR/$IMAGE_NAME"
    
    mkdir -p "$OUTPUT_DIR"
    
    echo "Downloading from: $IMAGE_URL"
    if [ -z "${ARTIFACTORY02_BDC_TOKEN:-}" ]; then
        echo "ERROR: ARTIFACTORY02_BDC_TOKEN is not set, cannot download QEMU image."
        exit 1
    fi
    curl -u "${USER}@bosch.com:${ARTIFACTORY02_BDC_TOKEN}" -L -o "$DOWNLOAD_PATH" "$IMAGE_URL"
    
    if [ ! -f "$DOWNLOAD_PATH" ]; then
        echo "ERROR: Failed to download image from $IMAGE_URL"
        exit 1
    fi
    
    if ! gzip -t "$DOWNLOAD_PATH" 2>/dev/null; then
        echo "ERROR: Downloaded file is not a valid gzip/tar.gz archive."
        rm -f "$DOWNLOAD_PATH"
        exit 1
    fi
    
    echo "Extracting archive to: $OUTPUT_DIR"
    tar -xzf "$DOWNLOAD_PATH" -C "$OUTPUT_DIR"
    
    if [ $? -ne 0 ]; then
        echo "ERROR: Failed to extract archive."
        rm -f "$DOWNLOAD_PATH"
        exit 1
    fi
    
    echo "Image downloaded and extracted successfully."
else
    echo "Deploy path exists: $DEPLOY_PATH"
    
    NETCOM_URL_FILE="$SCRIPT_DIR/netcom_gateway_binary_url.txt"
    NETCOM_BASE_URL="https://artifactory-02.boschdevcloud.com/artifactory/rbadas-shared-generic-dev-local/viper/mpc4/deployments/ET_etna_2"

    if [ -d "$(pwd)/aos" ]; then
        echo "Removing existing aos folder in current path: $(pwd)/aos"
        rm -rf "$(pwd)/aos"
    fi

    if [ -f "$NETCOM_URL_FILE" ]; then
        NETCOM_REL_PATH="$(sed 's/^[[:space:]]*//;s/[[:space:]]*$//' "$NETCOM_URL_FILE" | grep -v '^#' | head -n 1 || true)"
        if [ -n "$NETCOM_REL_PATH" ]; then
            DOWNLOAD_URL="$NETCOM_REL_PATH"
            if [[ "$NETCOM_REL_PATH" != http://* && "$NETCOM_REL_PATH" != https://* ]]; then
                DOWNLOAD_URL="$NETCOM_BASE_URL/$NETCOM_REL_PATH"
            fi

            ARCHIVE_NAME="$(basename "$DOWNLOAD_URL")"
            ARCHIVE_PATH="$SCRIPT_DIR/$ARCHIVE_NAME"

            if [ -f "$ARCHIVE_PATH" ] && gzip -t "$ARCHIVE_PATH" 2>/dev/null; then
                echo "Using existing netcom-gateway archive: $ARCHIVE_PATH"
            else
                if [ -f "$ARCHIVE_PATH" ]; then
                    echo "Cached archive is invalid, removing and re-downloading..."
                    rm -f "$ARCHIVE_PATH"
                fi
                if [ -z "${ARTIFACTORY02_BDC_TOKEN:-}" ]; then
                    echo "ERROR: ARTIFACTORY02_BDC_TOKEN is not set, cannot download netcom-gateway package."
                    exit 1
                fi
                echo "Downloading netcom-gateway binary from: $DOWNLOAD_URL"
                (
                    cd "$SCRIPT_DIR"
                    curl -u "${USER}@bosch.com:${ARTIFACTORY02_BDC_TOKEN}" -L -O "$DOWNLOAD_URL"
                )
                if ! gzip -t "$ARCHIVE_PATH" 2>/dev/null; then
                    echo "ERROR: Downloaded file is not a valid gzip/tar.gz archive. Possible auth failure."
                    rm -f "$ARCHIVE_PATH"
                    exit 1
                fi
            fi

            if [[ "$ARCHIVE_NAME" == *.tar.gz ]]; then
                EXTRACT_DIR="$(mktemp -d)"
                tar -xzf "$ARCHIVE_PATH" -C "$EXTRACT_DIR"

                rm -rf "$SCRIPT_DIR/aos"

                TOP_LEVEL_DIR_COUNT="$(find "$EXTRACT_DIR" -mindepth 1 -maxdepth 1 -type d | wc -l)"
                if [ "$TOP_LEVEL_DIR_COUNT" -ne 1 ]; then
                    echo "ERROR: Archive must contain exactly one top-level folder to rename as aos (extra files are allowed)."
                    rm -rf "$EXTRACT_DIR"
                    exit 1
                fi

                EXTRACTED_FOLDER="$(find "$EXTRACT_DIR" -mindepth 1 -maxdepth 1 -type d)"
                mv "$EXTRACTED_FOLDER" "$SCRIPT_DIR/aos"

                rm -rf "$EXTRACT_DIR"
                echo "Updated aos folder from netcom-gateway archive."
            else
                echo "ERROR: Downloaded file is not a .tar.gz archive: $ARCHIVE_NAME"
                exit 1
            fi
        else
            echo "No netcom-gateway binary path in $NETCOM_URL_FILE, skip download."
        fi
    else
        echo "File $NETCOM_URL_FILE not found, skip netcom-gateway download."
    fi

    bash updateimage.sh

    # Pre-initialize LAST_QNX_TARGET cache to avoid regeneration across environments
    mkdir -p output/option_files
    if [ ! -f output/option_files/standard ]; then
        cat > output/option_files/standard << EOF
LAST_QNX_TARGET="$QNX_TARGET"
LAST_OPT_REPOS="$QNX_TARGET"
LAST_OPT_TYPE="qemu"
EOF
    else
        # Update existing cache to match current paths
        sed -i "s|^LAST_QNX_TARGET=.*|LAST_QNX_TARGET=\"$QNX_TARGET\"|" output/option_files/standard
        sed -i "s|^LAST_OPT_REPOS=.*|LAST_OPT_REPOS=\"$QNX_TARGET\"|" output/option_files/standard
    fi

    source $HOME/mnt/ws/_build/qnxsdp_setup.sh
    mkqnximage --type=qemu --arch=aarch64le --build --ip=192.168.115.15 --sshd-pregen=yes
    mkifs output/build/ifs.build output/rb_arm64qemu.ifs
    qemu-img convert -f vmdk -O qcow2 output/disk-qemu.vmdk output/disk-qemu.qcow2
    qemu-img resize output/disk-qemu.qcow2 +4G
fi
