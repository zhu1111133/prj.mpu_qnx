#!/bin/bash

cd /qnx/qnx_images

# This is how the exm team did it:
# stdparams="-m 1024 -hda"
# stdparams="-m 1024 -cpu qemu64 -smp 2 -netdev tap,id=t0,ifname=tap0,script=no,downscript=no -device e1000,netdev=t0,mac=$mac -hda"
# qemu-system-x86_64 $stdparams exm-qnx_vm_x86_64-qemu.img -nographic

# working commandline with user network and portforwarding:
# qemu-system-x86_64 -m 1024 -cpu qemu64 -smp 2 -netdev user,id=t0,net=192.168.56.0/24,host=192.168.56.1,hostfwd=tcp:127.0.0.1:50002-192.168.56.51:22 -device e1000,netdev=t0,mac=52:54:00:12:34:50 -hda exm-qnx_vm_x86_64-qemu.img -nographic



processKill(){
  processName=$1
  pid_01=$(pidof $processName)
  if [ -z "$pid_01" ]; then
        echo "Process $processName not started."
  else
    kill $pid_01
    echo "Stopped process $processName" 
fi

}

verifyQNXsshConnections () {
  echo "$(date +'%T'): Trying to establish connection to QNX via SSH"
  counter=60
  while ! ssh -oConnectTimeout=3 -oBatchMode=yes -oStrictHostKeyChecking=no root@localhost -p 50002 "echo Test Connection to QNX Successful" 2> /dev/null
  do
  sleep 2
  printf "."
  counter=$((counter-1))
  if [ $counter -eq 0 ]
  then
    echo
    echo "$(date +'%T'): Timed out while waiting for SSH to connect to QNX after starting QEMU"
    echo 'QEMU Output: '
    cat /var/log/qemu_out.log
    echo 'QEMU Error Output :'
    cat /var/log/qemu_err.log

    return 1
  fi

  done
  echo "$(date +'%T'): QNX started."
return 0
}

executeConnectionCommands() {
  echo "Starting Virtual Switch vde_switch"
  if ! vde_switch -F -d -sock /tmp/myswitch; then
    echo "vde_switch start failed."
    processKill vde_switch
    return 1
  fi

  echo "Starting Virtual Router slirpvde, forwarding Host 50002 to 192.168.56.51:22"
  if ! slirpvde -socket /tmp/myswitch -d -L 50002:192.168.56.51:22 -H 192.168.56.1; then
    echo "slirpvde start failed."
    processKill vde_switch
    processKill slirpvde
    return 1
  fi

  echo "Starting QNX on QEMU. Logs go to /var/log/qemu_out.log and qemu_err.log."
  if ! qemu-system-x86_64 -m 1024 -cpu qemu64 -smp 2 -netdev vde,id=t0,sock=/tmp/myswitch -device e1000,netdev=t0,mac=52:54:00:12:34:50 -drive file=/qnx/qnx_images/qnx_vm_x86_64-qemu.img -serial file:/var/log/qemu_out.log -display none -daemonize -D /var/log/qemu_err.log; then
  echo "qemu-system-x86_64 start failed."
    processKill vde_switch
    processKill slirpvde
    processKill qemu-system-x86_64
    return 1
  fi

  if ! verifyQNXsshConnections
  then
    processKill vde_switch
    processKill slirpvde
    processKill qemu-system-x86_64
    return 1
  fi

return 0
}

# Using VDE Switch (works on debian, didn't work on ubuntu, most likely Ubuntu is compiled without vde support, do qemu-system-x86_64 -help | grep vde to see if the switches are in.
# Run the switch
for result in 1 2 3
do
  executeConnectionCommands
  result=$?
  echo "Result : $result"
  if [ $result -eq 0 ];
  then
    exit 0
  else
    sleep 5
fi
done
exit 1
