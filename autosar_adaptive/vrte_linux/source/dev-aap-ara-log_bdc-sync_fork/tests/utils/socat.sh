#!/bin/sh
set -exu

socat -u UNIX-LISTEN:dlt,reuseaddr,fork OPEN:dlt-unix.dump,creat
