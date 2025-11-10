#!/bin/bash

export WAYLAND_DISPLAY=/run/user/0/wayland-$1
export LD_LIBRARY_PATH=$LD_LIBRARY_PATH:/usr/hobot/lib/weston
