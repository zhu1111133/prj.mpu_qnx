target qnx 192.168.60.2:8000
upload ../_build_qnx_x86_64/tests/VRTE_QT/json_parser_QT /root/json_parser_QT
set environment LD_LIBRARY_PATH=/opt/vrte/lib/
#set solib-search-path str-psx-mem-health/_dep_QNX_x86_64
set sysroot /opt/tooling/qnx/qnx700_ga/target/qnx7/x86_64 #set sysroot /media/sf_D_DRIVE/VRTE/target_root
set nto-inherit-env 0
set solib-search-path  ../_bin_qnx_x86_64/lib:/opt/tooling/qnx/qnx700_ga/target/qnx7/x86_64/usr/lib:/media/sf_D_DRIVE/VRTE/target_root/opt/vrte/lib/:/media/sf_D_DRIVE/VRTE/target_root/usr/lib:/media/sf_D_DRIVE/VRTE/target_root/lib
set print pretty
break main
run
