#!/bin/ksh

io-sock -m fdt -m phy_fdt -d eqos -m realtek -o bootverbose
echo "Initial Network begin .."
## wait io-sock finished
sleep 6
count=10
while [ $count -gt 0 ]
do
    eth_if=`ifconfig  | grep eqos`
    if [ -n "$eth_if" ];then
        #echo "<debug> time : $count. $eth_if"
        if [ $# -eq 1 ]; then
            sleep 1
            ifconfig eqos1 inet $1 netmask 255.255.255.0 up
            start_sshd
        fi
        break
    fi
    sleep 1
    let count-=1
done

if [ $count -eq 0 ]; then
    echo "Initial Network fail !"
else
    echo "Initial Network success !"
fi
