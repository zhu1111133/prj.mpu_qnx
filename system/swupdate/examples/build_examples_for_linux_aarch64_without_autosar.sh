#!/bin/bash -e
set -eo pipefail
cd ../
./build_docker.sh ./build.sh -t test -o linux -a aarch64 -p ppj_fvg4 -d