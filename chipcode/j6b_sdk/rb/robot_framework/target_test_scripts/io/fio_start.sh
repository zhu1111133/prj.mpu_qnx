#!/bin/ksh

# create largefile
dd if=/dev/zero of=/ota/largefile bs=1M count=256
