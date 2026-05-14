#!/bin/bash
set -euo pipefail

show_help() {
    cat << EOF
Usage: bash mk_byd_ota_package.sh [OPTIONS]

DESCRIPTION:
    Generate BYD UDiskUpgrade_MPC4.zip.
    The package includes:
    1) Sign.json from script directory and Config.xml from mcubin/cpj_byd
    2) all zip files under ota_bosch_containers (copied to zip root)

OPTIONS:
    -d OTA_PACK_OUT_DIR   ota_pack_out directory path.
                          Default: <hobot_tools>/ota_pack_out
    -h, --help            Display this help message and exit

EXAMPLES:
    bash mk_byd_ota_package.sh
    bash mk_byd_ota_package.sh -d /path/to/ota_pack_out
EOF
}

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
ROOT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")/../../.." && pwd)"
OTA_PACK_OUT_DIR="${ROOT_DIR}/ota_pack_out"

while getopts "d:h-:" opt; do
    case "$opt" in
        d)
            OTA_PACK_OUT_DIR="$OPTARG"
            ;;
        h)
            show_help
            exit 0
            ;;
        -)
            case "${OPTARG}" in
                help)
                    show_help
                    exit 0
                    ;;
                *)
                    echo "[ERROR]: Unknown option --${OPTARG}" >&2
                    exit 1
                    ;;
            esac
            ;;
        \?)
            echo "[ERROR]: Unknown option -${OPTARG}" >&2
            exit 1
            ;;
        :)
            echo "[ERROR]: Option -${OPTARG} requires an argument" >&2
            exit 1
            ;;
    esac
done

shift $((OPTIND-1))
if [ "$#" -gt 0 ]; then
    echo "[ERROR]: Unexpected arguments: $*" >&2
    exit 1
fi

WORK_OTA_BOSCH_CONTAINER_DIR="${OTA_PACK_OUT_DIR}/ota_bosch_containers"
SIGN_JSON_PATH="${SCRIPT_DIR}/Sign.json"
PROJECT_ROOT_DIR="$(git -C "${SCRIPT_DIR}" rev-parse --show-toplevel 2>/dev/null || true)"
if [ -z "$PROJECT_ROOT_DIR" ]; then
    echo "[ERROR]: failed to locate repository root from: $SCRIPT_DIR" >&2
    exit 1
fi
CONFIG_XML_PATH="${PROJECT_ROOT_DIR}/mcubin/cpj_byd/Config.xml"
OUTPUT_ZIP="${OTA_PACK_OUT_DIR}/ota_byd_package/UDiskUpgrade_MPC4.zip"

echo "══════════════════════════════════════════════════════════════════"
echo "                    Generating BYD OTA Package"
echo "══════════════════════════════════════════════════════════════════"
echo "Set OTA_PACK_OUT_DIR: ${OTA_PACK_OUT_DIR}"
echo "Set WORK_OTA_BOSCH_CONTAINER_DIR: ${WORK_OTA_BOSCH_CONTAINER_DIR}"
echo "Set SIGN_JSON_PATH: ${SIGN_JSON_PATH}"
echo "Set CONFIG_XML_PATH: ${CONFIG_XML_PATH}"
echo "Set OUTPUT_ZIP: ${OUTPUT_ZIP}"

if [ ! -d "$WORK_OTA_BOSCH_CONTAINER_DIR" ]; then
    echo "[ERROR]: container directory not found: $WORK_OTA_BOSCH_CONTAINER_DIR" >&2
    exit 1
fi

if [ ! -f "$SIGN_JSON_PATH" ]; then
    echo "[ERROR]: Sign.json not found: $SIGN_JSON_PATH" >&2
    exit 1
fi

if [ ! -f "$CONFIG_XML_PATH" ]; then
    echo "[ERROR]: Config.xml not found: $CONFIG_XML_PATH" >&2
    exit 1
fi

TMP_TEMPLATE_DIR="$(mktemp -d)"
cleanup() {
    rm -rf "$TMP_TEMPLATE_DIR"
}
trap cleanup EXIT

cp "$SIGN_JSON_PATH" "${TMP_TEMPLATE_DIR}/Sign.json"
cp "$CONFIG_XML_PATH" "${TMP_TEMPLATE_DIR}/Config.xml"

python3 "${SCRIPT_DIR}/mk_byd_ota_package.py" \
    -c "$WORK_OTA_BOSCH_CONTAINER_DIR" \
    -t "$TMP_TEMPLATE_DIR" \
    -o "$OUTPUT_ZIP"

echo "[SUCCESS] BYD package generated: ${OUTPUT_ZIP}"