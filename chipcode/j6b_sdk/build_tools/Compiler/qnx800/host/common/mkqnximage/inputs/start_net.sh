#!/bin/sh
#include "inputs/definitions.inc"
#include "inputs/uids.inc"

if_up -p -r 20 __NETDEVICE__
ifconfig __NETDEVICE__ up
#if ! defined(OPT_IP_dhcp)
. __IFS_PATH__/build/options
ifconfig __NETDEVICE__ $OPT_IP
#endif
sysctl -w net.inet.icmp.bmcastecho=1 > /dev/null
#if ! defined(OPT_SECPOL_no)
sysctl -w qnx.sec.transition=1 > /dev/null
#elif defined(OPT_ROOT_no)
sysctl -w qnx.sec.droproot=__IO_SOCK_ID__:__IO_SOCK_ID__ > /dev/null
#endif

#if ! defined(OPT_SECPOL_no)
# If dhcpcd not run as root, need to give it read/write access to /dev/bpf
setfacl -m user:__DHCPCD_ID__:rw  /dev/bpf
#endif

exit 0
