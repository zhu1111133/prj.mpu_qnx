#!/bin/bash

#echo "@@@ arg1:$1, arg2:$2"

# show
if [ "$1" = "show" ] ; then
    if /sbin/ifconfig $2 ; then
        #echo "pass"
    :
    else
        #echo "fail"
        exit 1
    fi
fi

# down
if [ "$1" = "down" ] ; then
    if /sbin/ifconfig $2 down ; then
        #echo "pass"
        sleep 3
    else
        #echo "fail"
        exit 1
    fi
fi

# up
if [ "$1" = "up" ] ; then
    if /sbin/ifconfig $2 up ; then
        #echo "pass"
        sleep 60
    else
        #echo "fail"
        exit 1
    fi
fi
