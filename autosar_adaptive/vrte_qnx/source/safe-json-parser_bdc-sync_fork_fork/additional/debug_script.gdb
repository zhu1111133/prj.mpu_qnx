target qnx 192.168.60.2:8000
upload example.json /root/example.json
upload json_parser /root/json_parser
set environment LD_LIBRARY_PATH=/opt/vrte/lib/
#set solib-search-path str-psx-mem-health/_dep_QNX_x86_64
set sysroot /opt/tooling/qnx/qnx700_ga/target/qnx7/x86_64 #set sysroot /media/sf_D_DRIVE/VRTE/target_root
set nto-inherit-env 0
set solib-search-path  /opt/tooling/qnx/qnx700_ga/target/qnx7/x86_64/usr/lib:/media/sf_D_DRIVE/VRTE/target_root/opt/vrte/lib/:/media/sf_D_DRIVE/VRTE/target_root/usr/lib:/media/sf_D_DRIVE/VRTE/target_root/lib
set print pretty
break main
run
