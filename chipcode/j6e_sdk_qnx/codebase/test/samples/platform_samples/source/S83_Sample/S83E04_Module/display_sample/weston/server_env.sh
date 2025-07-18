#!/bin/bash
export LD_LIBRARY_PATH=$LD_LIBRARY_PATH:/usr/hobot/lib/weston
mkdir -p /run/user/0
mkdir -p /usr/share/X11/xkb
export XDG_RUNTIME_DIR=/run/user/0
export LIBSEATD_BACKEND=seatd
dpkg -i /app/sample/S83_Sample/S83E04_Module/display_sample/bin/weston-runtime_11.0.93_arm64.deb

