#!/bin/bash -e
set -eo pipefail
cd ../
./build_docker.sh ./build.sh -t miniz -p aarch64 