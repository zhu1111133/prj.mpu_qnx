#! /bin/ksh

min_pid=$1

if [ -n "$min_pid" ]; then
    echo "slay all pids excceed $min_pid"
    for pid in $(ls /proc/ | grep [1-9]); do
        if [ $pid -ge $min_pid ];then
            echo "slay $pid"
            slay -9 $pid
        fi
    done
fi

hamctrl -stop

prd_pid=`pidin ar| grep rb-exmd | grep -v "grep rb-exmd" | awk -F " " '{if ($2 == "rb-exmd") print $1}'`

if [ -z "$prd_pid" ];then
    echo "prd process not exist"
    exit
fi

children_pids=`pidin -f aeA  | grep $prd_pid | grep -v "^$prd_pid" | grep -v " grep " | awk -F " " '{print $1}'`
slay -9 $prd_pid

for pid in $(echo $children_pids); do
    slay -9 $pid
done