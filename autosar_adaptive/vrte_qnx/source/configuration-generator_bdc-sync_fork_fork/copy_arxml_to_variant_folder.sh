#!/bin/bash
set -eou pipefail

variant_id=$1
domain=$2

VARIANT_FOLDER=$(python3 helper/get_variant_entry.py --config=variant_mapping.yml --variant=${variant_id} --domain=${domain}   --print=path)
echo "##[debug]Using configuration: ${VARIANT_FOLDER}"
cp -pr ${VARIANT_FOLDER} _variant_info
