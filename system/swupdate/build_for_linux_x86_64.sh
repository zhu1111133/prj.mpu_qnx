#!/bin/bash -e
set -eo pipefail
./build_docker.sh ./build.sh -t app -p x86_64 -v
