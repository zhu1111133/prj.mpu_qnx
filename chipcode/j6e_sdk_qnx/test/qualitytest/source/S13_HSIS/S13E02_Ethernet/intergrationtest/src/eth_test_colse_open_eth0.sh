#!/bin/bash

# 关闭eth0网卡
if ifconfig eth0 down && ifconfig eth0 up; then
	    echo "0"
    else
	    echo "1"
fi

