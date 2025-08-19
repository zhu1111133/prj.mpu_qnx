#!/usr/bin/env bash
set -euxo pipefail

export user="$USER"
export pip_index_url="${PIP_INDEX_URL}"
export pip_extra_index_url="${PIP_EXTRA_INDEX_URL}"
export container_name="ut_build"
export image_name="${UT_BUILD_DOCKER_IMAGE}"