#!/usr/bin/env bash
set -euo pipefail

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
BACKEND_DIR="${SCRIPT_DIR}/MPWebServerPkg"
APP_DIR="${SCRIPT_DIR}/mpc4/MPWebApp_C++"

cd "${BACKEND_DIR}"

if [ ! -d .venv ]; then
    python3 -m venv .venv && .venv/bin/pip install "uvicorn[standard]"
else
    echo ".venv already exists, skipping setup"
fi

bash ./start_backend.sh
chmod -R +x .

cd "${APP_DIR}"
./build/Debug/bin/MPWebAppTest
