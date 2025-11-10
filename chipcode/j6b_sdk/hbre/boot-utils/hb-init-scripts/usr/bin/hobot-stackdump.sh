#!/bin/bash

grep -wq debug /etc/version && systemctl set-environment LD_PRELOAD=/usr/hobot/lib/libhookstackdump.so
dump_server -s
