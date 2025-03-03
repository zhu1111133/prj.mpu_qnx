#!/usr/bin/env bash
set -euxo pipefail
SCRIPT_DIR=$( cd -- "$( dirname -- "${BASH_SOURCE[0]}" )" &> /dev/null && pwd )

conan export-pkg . com-someip/current@pipeline/build -f
source .build_info
python3 tests/COMMON_BT/scripts/bt_setup.py -v "${VARIANT_ID}" -d "${DOMAIN}" -p "${VARIANTDATAPACKAGENAME}" --debug
"${SCRIPT_DIR}"/bt_install_scapy_image.sh
