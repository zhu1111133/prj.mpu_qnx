#!/bin/sh
#set -x

#setting proper message queue size
ulimit -q unlimited
echo 131072 >/proc/sys/fs/mqueue/msgsize_max

# to enable core dump
ulimit -c unlimited

ulimit -a
