#!/bin/bash

result=$(phytool read eth0/0xe/2)

if [ "$result" = "0x0141" ]; then
	    echo "0"
    else
	        echo "1"
fi

