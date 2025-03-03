#!/usr/bin/env bash
set -exo pipefail

PORT=${1:-2210}
TOOLS_DIR=yocto-tools

scp -o "StrictHostKeyChecking=no" -P "${PORT}" -r "${TOOLS_DIR}" root@localhost:
ssh -o "StrictHostKeyChecking=no" root@localhost -p "${PORT}" opkg install --force-reinstall "${TOOLS_DIR}"/*
