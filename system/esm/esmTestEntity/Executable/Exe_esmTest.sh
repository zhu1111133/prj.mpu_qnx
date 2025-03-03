#!/bin/bash

export LD_LIBRARY_PATH=/proc/boot:/lib:/usr/lib:/lib/dll/pci:/opt/vrte/lib:/opt/vrte/usr/lib/
cd /opt/app/esm/bin/

for arg in "$*"
do
	./Exe_esmTest $arg
done
