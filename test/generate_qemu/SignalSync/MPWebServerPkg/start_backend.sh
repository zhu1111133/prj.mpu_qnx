#!/bin/bash

set -Eeuo pipefail

SCRIPT_DIR=$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)
VENV_DIR="${SCRIPT_DIR}/.venv"
PYTHON_BIN="${PYTHON_BIN:-python3}"
BACKEND_PORT="${BACKEND_PORT:-8000}"

echo "Starting Signal Sync System..."

if [[ -f "${SCRIPT_DIR}/backend.pid" ]] && kill -0 "$(cat "${SCRIPT_DIR}/backend.pid")" 2>/dev/null; then
    echo "Stopping existing backend process..."
    kill "$(cat "${SCRIPT_DIR}/backend.pid")"
fi

if [[ ! -x "${VENV_DIR}/bin/python" ]]; then
    "${PYTHON_BIN}" -m venv "${VENV_DIR}"
fi

if ! "${VENV_DIR}/bin/python" -c "import fastapi, uvicorn, pydantic" >/dev/null 2>&1; then
    "${VENV_DIR}/bin/python" -m pip install --upgrade pip >/dev/null
    "${VENV_DIR}/bin/python" -m pip install -r "${SCRIPT_DIR}/requirements.txt"
fi

# Start backend
cd "${SCRIPT_DIR}"
nohup "${VENV_DIR}/bin/python" -m uvicorn main:app --host 0.0.0.0 --port "${BACKEND_PORT}" > backend.log 2>&1 &
echo $! > backend.pid
cd ..

# # Start C++ app
# cd cpp_app
# nohup ./signal_app > cpp.log 2>&1 &
# echo $! > cpp.pid
# cd ..

sleep 1

# Open UI
# explorer.exe http://localhost:8000

echo "All services started."
