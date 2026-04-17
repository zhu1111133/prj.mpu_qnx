#!/bin/bash

set -Eeuo pipefail

SCRIPT_DIR=$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)

echo "Stopping Signal Sync System..."

stop_pid() {
    local name="$1"
    local pidfile="$2"

    if [[ -f "${pidfile}" ]]; then
        local pid
        pid=$(cat "${pidfile}" | tr -d '[:space:]')
        if [[ -n "${pid}" ]] && kill -0 "${pid}" 2>/dev/null; then
            echo "Stopping ${name} (PID ${pid})..."
            kill "${pid}"
            # Wait up to 5s for clean exit
            local i=0
            while kill -0 "${pid}" 2>/dev/null && (( i < 10 )); do
                sleep 0.5
                (( i++ ))
            done
            if kill -0 "${pid}" 2>/dev/null; then
                echo "  ${name} did not stop cleanly, sending SIGKILL..."
                kill -9 "${pid}"
            fi
        else
            echo "${name}: not running."
        fi
        rm -f "${pidfile}"
    else
        echo "${name}: no PID file found."
    fi
}

stop_pid "Backend"  "${SCRIPT_DIR}/backend.pid"
stop_pid "Frontend" "${SCRIPT_DIR}/frontend.pid"

echo ""
echo "All services stopped."
