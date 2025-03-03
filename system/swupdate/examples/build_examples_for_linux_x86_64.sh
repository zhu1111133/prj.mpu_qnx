#!/bin/bash -e
set -eo pipefail
cd ../
./build_docker.sh ./build.sh -t test -p x86_64 -v
