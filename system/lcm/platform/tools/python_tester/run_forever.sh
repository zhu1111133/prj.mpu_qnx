#! /bin/bash
i=0
while [ 1 ];do
    python3 client.py
    result=$?
    if [ $result -ne 0 ];then
        break
    fi
    ((i++))
    echo "run $i times"
done
