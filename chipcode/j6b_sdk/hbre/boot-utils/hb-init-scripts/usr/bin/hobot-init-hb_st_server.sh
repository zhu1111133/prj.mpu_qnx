#!/bin/bash

if cat "/proc/cmdline" | grep -q "dm-verity"; then
        /usr/hobot/bin/hb_st_server
else
        systemctl stop hobot-hbst.service
fi
