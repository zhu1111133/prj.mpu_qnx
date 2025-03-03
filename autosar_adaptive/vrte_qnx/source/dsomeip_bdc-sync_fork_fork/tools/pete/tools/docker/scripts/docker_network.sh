#!/usr/bin/env bash
set -euo pipefail

set +u
SUBNET=${1:-com-test-net}
SUBNETMASK=${2:-192.168.111.0/24}
DOCKER_GATEWAY_ADDRESS=${3:-192.168.111.1}
BRIDGE_IF=${4:-br0}
set -u

docker network create \
    --driver=bridge \
    -o "com.docker.network.bridge.name"="$BRIDGE_IF" \
    --gateway="$DOCKER_GATEWAY_ADDRESS" \
    --subnet="$SUBNETMASK" \
    "$SUBNET"
