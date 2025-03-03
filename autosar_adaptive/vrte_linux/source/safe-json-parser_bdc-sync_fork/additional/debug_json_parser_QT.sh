#!/bin/sh
export BINARY=../_build_qnx_x86_64/tests/VRTE_QT/json_parser_QT
cgdb -d /opt/tooling/qnx/qnx700_ga/host/linux/x86_64/usr/bin/ntox86_64-gdb $BINARY -- -x debug_script_QT.gdb
