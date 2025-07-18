#!/bin/ksh

ps -el > /log/lowmem.ps.txt
pidin pmem  > /log/lowmem.pidin.txt
dmesg > /log/lowmem.dmesg.txt
sync
hogs -s 1 -i 1 -m etsp -S m -l 30 > /log/lowmem.hogs.txt
sync