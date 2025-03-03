#!/usr/bin/env bash
set -euxo pipefail

docker build tools/docker/ubuntu2004-extended -t ubuntu2004-extended
