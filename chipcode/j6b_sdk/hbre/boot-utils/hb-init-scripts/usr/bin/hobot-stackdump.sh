#!/bin/bash

if grep -wq debug /etc/version; then
    systemctl set-environment LD_PRELOAD=/usr/hobot/lib/libhookstackdump.so
    dump_server -s
else
    systemctl stop hobot-stackdump.service
fi
