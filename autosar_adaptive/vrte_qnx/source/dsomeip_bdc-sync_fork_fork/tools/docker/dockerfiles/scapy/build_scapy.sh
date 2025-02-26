#!/usr/bin/env bash
set -euo pipefail

SCRIPT_PATH="$( cd -- "$(dirname "$0")" >/dev/null 2>&1 ; pwd -P )"

docker build -t scapy "${SCRIPT_PATH}"
