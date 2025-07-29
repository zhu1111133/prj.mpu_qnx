#!/usr/bin/env bash
set -euxo pipefail

export DOCKER_WS_PATH="$(pwd)"
export user="$USER"
export pip_index_url="${PIP_INDEX_URL}"
export pip_extra_index_url="${PIP_EXTRA_INDEX_URL}"
export container_name="dsomeip_bt"
export image_name="${BT_RUN_DOCKER_IMAGE}"
