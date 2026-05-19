#!/bin/bash
if [[ -z "$QNX_HOST" ]]; then
    for d in "$HOME"/.conan2/p/qnx_*/p/qos*/; do
        [[ -d "$d/host/linux/x86_64/usr/bin" ]] && { QNX_HOST="$d/host/linux/x86_64"; break; }
    done
fi
export QNX_HOST QNX_CONFIGURATION="$HOME/.qnx"
exec "$QNX_HOST/usr/bin/ntoaarch64-objcopy" "$@"
