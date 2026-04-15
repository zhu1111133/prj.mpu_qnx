#!/bin/bash
#
# KMS Partition Config Selector for gen_gpt.py
#
# This script patches gen_gpt.py calls to use the correct partition
# configuration directory based on PART_BUILD_WITH_KMS_KEYS environment variable.
#
# Usage: Source this script before calling gen_gpt.py
#   source partition_config_selector.sh
#   python3 gen_gpt.py [args]
#

# Determine which partition config directory to use
if [ "${PART_BUILD_WITH_KMS_KEYS}" == "y" ]; then
    PARTITION_SUB_CONFIG="sub_config_kms"
    echo "[INFO] KMS Mode: Using partition_config_files/${PARTITION_SUB_CONFIG}/"
else
    PARTITION_SUB_CONFIG="sub_config"
    echo "[INFO] Local Mode: Using partition_config_files/${PARTITION_SUB_CONFIG}/"
fi

export PARTITION_SUB_CONFIG

# Function to update partition JSON references
update_partition_config_refs() {
    local gpt_config="$1"
    
    if [ ! -f "$gpt_config" ]; then
        echo "[WARNING] GPT config not found: $gpt_config"
        return 1
    fi
    
    # Create backup
    cp "$gpt_config" "${gpt_config}.bak"
    
    # Replace sub_config directory references
    if [ "${PART_BUILD_WITH_KMS_KEYS}" == "y" ]; then
        sed -i 's|/sub_config/|/sub_config_kms/|g' "$gpt_config"
        echo "[INFO] Updated $gpt_config to use sub_config_kms"
    else
        sed -i 's|/sub_config_kms/|/sub_config/|g' "$gpt_config"
        echo "[INFO] Updated $gpt_config to use sub_config"
    fi
}

# Auto-update GPT_CONFIG if set
if [ -n "$GPT_CONFIG" ] && [ -f "$GPT_CONFIG" ]; then
    update_partition_config_refs "$GPT_CONFIG"
fi

echo "[INFO] Partition config selector ready"
echo "       PARTITION_SUB_CONFIG=${PARTITION_SUB_CONFIG}"
