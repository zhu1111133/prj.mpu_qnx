#!/bin/bash

set -Eeuo pipefail

SCRIPT_DIR=$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)
VENV_DIR="${SCRIPT_DIR}/.venv"
PYTHON_BIN="${PYTHON_BIN:-python3}"
CONFIG_FILE="${SCRIPT_DIR}/config.ini"

echo "Starting Signal Sync System..."

_cfg_get() {
    local section="$1" key="$2" fallback="$3"
    "${PYTHON_BIN}" - << PYEOF
import configparser, sys
c = configparser.ConfigParser()
c.read("${CONFIG_FILE}")
print(c.get("${section}", "${key}", fallback="${fallback}"))
PYEOF
}

BACKEND_HOST=$(_cfg_get "server" "host" "0.0.0.0")
BACKEND_PORT=$(_cfg_get "server" "port" "8000")
FRONTEND_DEV_PORT=$(_cfg_get "frontend" "dev_port" "3000")

echo "  Config  : ${CONFIG_FILE}"
echo "  Backend : ${BACKEND_HOST}:${BACKEND_PORT}"

if [[ -f "${SCRIPT_DIR}/backend.pid" ]] && kill -0 "$(cat "${SCRIPT_DIR}/backend.pid")" 2>/dev/null; then
    echo "Stopping existing backend process (PID $(cat "${SCRIPT_DIR}/backend.pid"))..."
    kill "$(cat "${SCRIPT_DIR}/backend.pid")"
    sleep 1
fi

if [[ -f "${SCRIPT_DIR}/frontend.pid" ]] && kill -0 "$(cat "${SCRIPT_DIR}/frontend.pid")" 2>/dev/null; then
    echo "Stopping existing frontend process (PID $(cat "${SCRIPT_DIR}/frontend.pid"))..."
    kill "$(cat "${SCRIPT_DIR}/frontend.pid")"
    sleep 1
fi

if [[ ! -x "${VENV_DIR}/bin/python" ]]; then
    echo "Creating Python virtual environment..."
    "${PYTHON_BIN}" -m venv "${VENV_DIR}"
fi

if ! "${VENV_DIR}/bin/python" -c "import fastapi, uvicorn, pydantic, websockets" >/dev/null 2>&1; then
    echo "Installing Python dependencies..."
    "${VENV_DIR}/bin/python" -m pip install --upgrade pip --quiet
    "${VENV_DIR}/bin/python" -m pip install -r "${SCRIPT_DIR}/requirements.txt" "uvicorn[standard]" --quiet
fi

echo "Starting backend (${BACKEND_HOST}:${BACKEND_PORT})..."
cd "${SCRIPT_DIR}"
nohup "${VENV_DIR}/bin/python" -m uvicorn main:app \
    --host "${BACKEND_HOST}" \
    --port "${BACKEND_PORT}" > backend.log 2>&1 &
echo $! > backend.pid
echo "Backend PID: $(cat backend.pid)"

if [[ -d "${SCRIPT_DIR}/frontend/node_modules" ]]; then
    echo "Starting frontend (port ${FRONTEND_DEV_PORT})..."
    cd "${SCRIPT_DIR}/frontend"
    PORT="${FRONTEND_DEV_PORT}" BROWSER=none nohup npm start > "${SCRIPT_DIR}/frontend.log" 2>&1 &
    echo $! > "${SCRIPT_DIR}/frontend.pid"
    echo "Frontend PID: $(cat "${SCRIPT_DIR}/frontend.pid")"
    cd "${SCRIPT_DIR}"
    sleep 3
    echo "UI available at: http://localhost:${FRONTEND_DEV_PORT}"
elif [[ -d "${SCRIPT_DIR}/frontend/build" ]]; then
    echo "Frontend: static build detected — served by backend at http://${BACKEND_HOST}:${BACKEND_PORT}"
    echo "" > "${SCRIPT_DIR}/frontend.pid"
else
    echo "WARNING: No frontend found. Run 'cd frontend && npm install' to set up."
    echo "" > "${SCRIPT_DIR}/frontend.pid"
fi

sleep 1

echo ""
echo "All services started."
echo "  Backend : http://${BACKEND_HOST}:${BACKEND_PORT}"
