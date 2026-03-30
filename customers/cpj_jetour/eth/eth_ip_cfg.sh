#!/bin/ksh

#---for  cpj_jetour proj---

io-sock -m fdt -m phy_fdt -d dwceqos  -o bootverbose
##io-sock -m fdt -m phy_fdt -d eqos -m switch_phy -o bootverbose
echo "Initial Network begin .."
## wait io-sock finished
if_up -p dwceqos0
if_up -p dwceqos1
count=5
while [ $count -gt 0 ]
do
    eth_if=`ifconfig  | grep dwceqos`
    if [ -n "$eth_if" ];then
        echo "<debug> time : $count. $eth_if"
        ##if [ $# -ge 1 ]; then
        ifconfig dwceqos0 down
        ifconfig dwceqos0 name eth0
        ifconfig eth0 up
        #sleep 1
        ifconfig dwceqos1 down
        ifconfig dwceqos1 name eth1
        ifconfig eth1 inet 10.43.0.28 netmask 255.255.255.0 up

        #/proc/boot/.ssh-server.sh
        ##fi
        break
    fi
    ##sleep 1
    let count-=1
done

if [ $count -eq 0 ]; then
    echo "Initial Network fail !"
else
    echo "Initial Network success !"
fi
