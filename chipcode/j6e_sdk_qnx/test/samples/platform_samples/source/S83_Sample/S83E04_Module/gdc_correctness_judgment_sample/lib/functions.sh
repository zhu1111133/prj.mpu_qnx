#!/bin/sh

# 5.1.0 -> j5
# 5.2.0 -> j5p
socver() {
    grep -E -o 'hobot.socver=[0-9.]+' /proc/cmdline | awk -F = '{print $2}'
}

prepare_env()
{
    ln -sf $TC_DIR/../models .
    ln -sf $TC_DIR/../configs .

    if [ "$(socver)" == "5.1.0" ]; then
	echo "this demo no support on j5"
	exit 1
    fi
}
