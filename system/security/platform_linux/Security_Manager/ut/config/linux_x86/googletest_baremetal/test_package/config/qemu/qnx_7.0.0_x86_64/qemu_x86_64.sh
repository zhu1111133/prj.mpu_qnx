#!/bin/bash

CURRENT_FILE_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" >/dev/null 2>&1 && pwd)"
HDA=${CURRENT_FILE_DIR}/ifs.qcow2
HDB=${CURRENT_FILE_DIR}/fs.qcow2
SSH_HOST_PORT=2222
MEMORY=1024
CORE_NO=1

echo "Start qemu qnx...."
qemu-system-x86_64 --m ${MEMORY} -boot c -smp ${CORE_NO} -hda ${HDA} -hdb ${HDB} -device vmxnet3,netdev=n1 -netdev user,id=n1,hostfwd=tcp::${SSH_HOST_PORT}-:22 $@

echo "SSH info:"
echo "  address:  localhost"
echo "  port:     ${SSH_HOST_PORT}"
echo "  user:     qnxuser"
echo "  password: qnxuser"
echo 
echo "Example: ssh qnxuser@localhost -p ${SSH_HOST_PORT}"