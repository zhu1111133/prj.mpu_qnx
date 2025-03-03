#!/usr/bin/env bash
set -exo pipefail

PORT=${1:-2210}
TOOLS_DIR=yocto-tools

scp -o "StrictHostKeyChecking=no" -P "${PORT}" -r ${TOOLS_DIR}/tcpdump_*.ipk root@localhost:
scp -o "StrictHostKeyChecking=no" -P "${PORT}" -r ${TOOLS_DIR}/libpcap1_*.ipk root@localhost:
ssh -o "StrictHostKeyChecking=no" root@localhost -p "${PORT}" opkg install --force-reinstall libpcap1_*.ipk tcpdump_*.ipk
