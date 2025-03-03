#!/bin/bash

scriptPath="$( cd "$( dirname "${BASH_SOURCE[0]}" )" >/dev/null 2>&1 && pwd )"
. /$scriptPath/qemu-target.sh QNX vm_x86_64 192.168.56.51 qemu.log
ssh root@192.168.56.51 "/usr/bin/pdebug 1234"