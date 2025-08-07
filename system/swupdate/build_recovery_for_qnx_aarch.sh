#!/bin/bash -e
set -eo pipefail
./build_docker.sh ./build.sh -t recovery -o qnx -a aarch64 -p ppj_fvg4
