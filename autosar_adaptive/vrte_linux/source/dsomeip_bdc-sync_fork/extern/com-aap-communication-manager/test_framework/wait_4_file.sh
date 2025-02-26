#!/bin/sh
. /etc/profile
while ! test -f "/$1"; do
  sleep 1
done
