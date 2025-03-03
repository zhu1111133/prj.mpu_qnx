#!/usr/bin/env bash
set -euxo pipefail

export user="$USER"
export pip_index_url="https://pkgs.dev.azure.com/bosch-denso-common/_packaging/python-common/pypi/simple"
export pip_extra_index_url="https://pkgs.dev.azure.com/bosch-denso-common/VRTE-Infrastructure/_packaging/python/pypi/simple/"
export container_name="ut_build"
export image_name="ubuntu2004-extended:latest"