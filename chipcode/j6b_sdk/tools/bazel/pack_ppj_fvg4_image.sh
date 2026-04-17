#!/usr/bin/env bash

set -euo pipefail

if [[ "$#" -ne 3 ]]; then
    echo "usage: $0 <payload-bin> <partition-json> <output-img>" >&2
    exit 1
fi

payload_bin="$1"
partition_json="$2"
output_img="$3"

workspace_root="${BUILD_WORKSPACE_DIRECTORY:-$PWD}"
sdk_root="${workspace_root}/chipcode/j6b_sdk"
build_tools_dir="${sdk_root}/build_tools"
secure_tools_dir="${build_tools_dir}/hobot_tools/secure_tools"
partition_cfg_dir="${sdk_root}/device/horizon/j6/partition_config_files"
secure_cfg_dir="${sdk_root}/device/horizon/j6/secure_keys_files"
target_deploy_dir="${sdk_root}/out/debug-qnx-64/target/deploy"
product_image_dir="$(dirname "${output_img}")"

mkdir -p "${product_image_dir}/ota_signed_img"
cp "${payload_bin}" "${output_img}"

export PATH="${PATH}:/bin"
export HR_TARGET_PROJECT="j6b"
export HR_TARGET_MODE="debug"
export SRC_BUILD_TOOLS_DIR="${build_tools_dir}"
export SRC_SECURE_TOOLS_DIR="${secure_tools_dir}"
export PART_CRYPT_KEY_PATH="${secure_cfg_dir}"
export ENV_CONFIG_FILE="${partition_cfg_dir}/part_env.json"
export ENV_SECURE_CONFIG_FILE="${secure_cfg_dir}/secure_env.json"
export PART_BUILD_WITH_KMS_KEYS="n"
export TARGET_DEPLOY_DIR="${target_deploy_dir}"
export PRODUCT_IMAGE_DIR="${product_image_dir}"
export PART_MISC_ENC_MODE="fips"
export GPT_CONFIG="${partition_cfg_dir}/j6b-gpt.json"
export GPT_RECOVERY_CONFIG="${partition_cfg_dir}/j6b-gpt-recovery.json"
export SRC_GPT_CONFIG_DIR="${partition_cfg_dir}"
export NOR_IMG_HEADER_SUPPORT="true"
export PART_RECOVERY_ENABLE="false"
export LIFE_LEVEL="L0"
# Ensure python3 site-packages are on PYTHONPATH (Bazel genrules run with env -)
# Use the build-python3-env which has cryptography and matching cffi
export PATH="/root/.local/build-python3-env/bin:${PATH}"
_py_site="$(python3 -c 'import site; print(":".join(site.getsitepackages()))' 2>/dev/null || true)"
export PYTHONPATH="${build_tools_dir}/hobot_tools/core:${secure_tools_dir}${_py_site:+:${_py_site}}"

bash "${build_tools_dir}/hobot_tools/core/pack_flash_img.sh" add_header_sign \
    "${partition_json}" \
    "${output_img}" \
    ota_signed_img