#!/usr/bin/env bash
set -euo pipefail

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
BACKEND_DIR="${SCRIPT_DIR}/MPWebServerPkg"
APP_DIR="${SCRIPT_DIR}/MPWebApp/bin"

cd "${BACKEND_DIR}"

if [ ! -d .venv ]; then
    python3 -m venv .venv && .venv/bin/pip install "uvicorn[standard]"
    chmod -R +x .
else
    echo ".venv already exists, skipping setup"
fi
############## STOP SERVICES ##############
bash ./startServer.sh

cd "${APP_DIR}"
./SignalSyncRunner
############## STOP SERVICES ##############
cd "${BACKEND_DIR}"
bash ./stopServer.sh
