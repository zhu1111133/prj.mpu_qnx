#!/bin/bash -e
set -eo pipefail
./build_docker.sh ./build.sh -t app -o linux -a aarch64 -v -p ppj_fvg4 -d