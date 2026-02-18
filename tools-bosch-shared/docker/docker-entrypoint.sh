#!/bin/bash
set -eu -o pipefail

USER_ID="${USER_ID:-$(id -u)}"
USER_NAME="${USER_NAME:-user}"
GROUP_ID="${GROUP_ID:-$(id -g)}"
GROUP_NAME="${GROUP_NAME:-${USER_NAME}}"

if getent group "${GROUP_ID}" > /dev/null; then
    echo "Group gid=${GROUP_ID} already exists"
else
    groupadd --gid "${GROUP_ID}" "${GROUP_NAME}"
fi

if getent passwd "${USER_ID}" > /dev/null; then
    echo "User uid=${USER_ID} already exists"
else
    useradd --no-log-init --create-home --home-dir "/home/${USER_NAME}" --shell "/bin/bash" --gid "${GROUP_ID}" --uid "${USER_ID}" "${USER_NAME}"
    chown "${USER_ID}":"${GROUP_ID}" "/home/${USER_NAME}"
    cp -an /etc/skel/. "/home/${USER_NAME}"
    chown "${USER_ID}":"${GROUP_ID}" "/home/${USER_NAME}" "/home/${USER_NAME}/.bash_logout" "/home/${USER_NAME}/.bashrc" "/home/${USER_NAME}/.profile"
    if [[ $(id -u) -eq "${USER_ID}" ]]; then
        export HOME="/home/${USER_NAME}"
    fi
fi

SRC_DIR="/build-python3-env/"
DEST_DIR="$HOME/.local/build-python3-env"
mkdir -p "$DEST_DIR"
rsync -avr --quiet "$SRC_DIR" "$DEST_DIR"
chown -R "${USER_ID}":"${GROUP_ID}" "$DEST_DIR"

if [[ $(id -u) -eq 0 ]]; then
    exec gosu "${USER_ID}:${GROUP_ID}" "$@"
fi

exec "$@"
