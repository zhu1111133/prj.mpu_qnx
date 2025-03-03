#!/bin/bash -e

SCRIPTPATH_OLD=$(pwd)
SCRIPT=$(readlink -f "$0")
export SCRIPTPATH=$(dirname "$SCRIPT")
echo "SCRIPTPATH: $SCRIPTPATH"

export QEMU_PATH=${HOME}/QEMU/qemu_fs/
result=$(ps -ef | grep qemu_session | grep -v grep | wc -l)


if [ ${result} -eq 0 ]; then
    echo "tmux will be create"
    tmux new -d -s qemu_session -n window0
    tmux split-window -h -t qemu_session:window0
fi
sleep_time=1
if [ "$(ps -ef | grep qemu-x86_64 | grep -v grep)X" == "X" ]; then
    echo "qemu-x86_64 will be start "
    tmux send -t qemu_session:window0.0 "cd ${QEMU_PATH} && ./qemu-x86_64.sh" ENTER || exit 0
    sleep_time=10
fi

#tmux send -t qemu_session:window0.0 "sleep ${sleep_time}  && cd /opt/app/ && ls" ENTER
#tmux send -t qemu_session:window0.1 "sleep ${sleep_time} && echo 4 | ${SCRIPTPATH}/deploy.sh " ENTER
tmux select-pane -R
tmux a -t qemu_session



