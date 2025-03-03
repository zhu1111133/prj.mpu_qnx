#!/bin/bash
#
# The build file for QNX Neutrino booting on QEMU standard PC
# Input file for mkifs
#
# For explanation see documentation of mkifs that may be found at:
# http://www.qnx.com/developers/docs/7.0.0/#com.qnx.doc.neutrino.utilities/topic/m/mkifs.html
#
cat > boot.build << EOF
# Start address of image
[image=0x1400000]
# Image
[virtual=x86_64,bios +compress] boot = {
    startup-x86 -v
    PATH=/sbin:/usr/sbin:/bin:/usr/bin:/proc/boot:/x86_64/sbin:/x86_64/usr/sbin:/x86_64/bin:/x86_64/usr/bin LD_LIBRARY_PATH=/proc/boot:/lib:/usr/lib:/lib/dll:/lib/dll/pci:/x86_64/lib:/x86_64/usr/lib:/x86_64/lib/dll $qnx_kernel -v
}
# Startup script
[+script] startup-script = {
    procmgr_symlink ../../proc/boot/ldqnx-64.so.2 /usr/lib/ldqnx-64.so.2
    display_msg "Welcome to QNX Neutrino SDP 7.1 on qemu x86_64 system for VRTE Test!"

    display_msg "Starting slogger2 server ..."
    ENV=/etc/profile
    slogger2 -s2048k &
    waitfor /dev/slog2

    display_msg "Starting PCI server ..."
    PCI_HW_MODULE=/lib/dll/pci/pci_hw-Intel_x86.so
    PCI_SLOG_MODULE=/lib/dll/pci/pci_slog2.so
    PCI_DEBUG_MODULE=/lib/dll/pci/pci_debug2.so
    PCI_BASE_VERBOSITY=0
    pci-server --aspace-enable
    waitfor /dev/pci

    display_msg "Starting serial driver ..."
    devc-ser8250 -e -b115200
    waitfor /dev/ser1
    reopen /dev/ser1
    
    sh /proc/boot/blk-start.sh
    
    display_msg "Starting some common services ..."
    dumper -d /tmp
    pipe
    random -t
    mqueue
    fs-nfs3
    devc-pty
    sh /proc/boot/net-start.sh
    #Use this script if some additional setup is required.
    sh /proc/boot/user-start.sh
    
    display_msg "Starting shell ..."
    HOME=/root
    SYSNAME=nto
    TERM=qansi
    [+session] ksh &
}

# Define standard shell with a link
[type=link] /bin/sh=/proc/boot/ksh
# Make a folder for mounting the external filesystem
[type=dir] /opt

# ldqnx-64.so.2 required since QNX 7.1 because ldd has been moved there
ldqnx-64.so.2

#######################################################################
# libraries for new PCI driver
#######################################################################
libpci.so
[-followlink search=${QNX_TARGET}/${PROCESSOR}] /lib/dll/pci/=lib/dll/pci

# When build the prebuild IFS, the build server may include the PCI HW module dependance package
# in the ../install directory, so explicitly include the pci HW module libraries here to override
# them that get from the ${QNX_TARGET} directory.
# You could comment out them to remove the dupicated copy in IFS after you installed the proper PCI
# packages in your SDP enviornment
/lib/dll/pci/pci_hw-Intel_x86.so=pci/pci_hw-Intel_x86.so
/lib/dll/pci/pci_hw-AMD_x86.so=pci/pci_hw-AMD_x86.so
#######################################################################
/lib/dll/pci/pci_bkwd_compat.so=dll/pci/pci_bkwd_compat.so
/lib/dll/pci/pci_slog2.so=dll/pci/pci_slog2.so
/lib/dll/pci/pci_debug2.so=dll/pci/pci_debug2.so
libc.so
libcam.so
libcatalog.so
libgcc_s.so.1
io-blk.so
fs-qnx6.so
cam-disk.so
libm.so
libz.so
libsecpol.so
libslog2.so
libslog2parse.so
libtracelog.so
libpps.so
libbacktrace.so
libsocket.so
devnp-e1000.so
libcrypto.so
libqcrypto.so
libdevice-publisher.so
libregex.so
librpc.so
libqh.so
# Any plugin lib for qcrypto, required for 'random' to work
qcrypto-openssl.so
/usr/lib/libncursesw.so=libncursesw.so
/usr/lib/libc++.so=libc++.so
/usr/lib/libiconv.so=libiconv.so
#/usr/lib/libstdc++.so.6=libstdc++.so.6
#/usr/lib/libstdc++.so.6.0.25=libstdc++.so.6.0.25
/usr/lib/libmq.so=libmq.so
/usr/lib/libpanelw.so=libpanelw.so
/usr/lib/terminfo=\${QNX_TARGET}/usr/lib/terminfo
/usr/lib/libssl.so=libssl.so
/usr/lib/libpam.so=libpam.so
/usr/lib/libcrypto.so=libcrypto.so
/usr/lib/libbz2.so.1=libbz2.so.1
/usr/lib/liblzma.so.5=liblzma.so.5
/usr/lib/libxml2.so.2.9.5=libxml2.so.2
# [+followlink]${QNX_TARGET}/${PROCESSOR}/usr/lib/perl5/5.24.0/=/usr/lib/perl5/5.24.0/
# [+followlink]${QNX_TARGET}/${PROCESSOR}/usr/lib/python2.7/=/usr/lib/python2.7/
[data=copy]

# Profile..
/etc/profile={
export SYSNAME=nto
export TERM=qansi
# set PCI environment
export PCI_HW_MODULE=/lib/dll/pci/pci_hw-Intel_x86.so
export PCI_BKWD_COMPAT_MODULE=/lib/dll/pci/pci_bkwd_compat.so
export PCI_SLOG_MODULE=/lib/dll/pci/pci_slog2.so
export PCI_DEBUG_MODULE=/lib/dll/pci/pci_debug2.so
export PCI_BASE_VERBOSITY=0
export LD_LIBRARY_PATH=/proc/boot:/lib:/usr/lib:/lib/dll/pci:$vm_share_remote_vrte_libs
export PATH=/sbin:/usr/sbin:/bin:/usr/bin:/proc/boot:$vm_share_remote_vrte_bins:$vm_share_remote_testapps
export VSOMEIP_CONFIGURATION=$vm_share_remote_testapps_vsomeip_cfg
}

# Configuration file of the qcrypto library, required for 'random' to work
/etc/qcrypto.conf={
openssl tags=*
}

# Script for block devices
blk-start.sh={
#!/bin/sh
PCI_DEVICE_LIST=/dev/shmem/pci_device.list
# please change the device name below to the actual name of block device
BLK_DEVICE=hd0t177.1

# supported list for the block devices
SATA_1022_7801=1022/7801
EIDE_8086_7111=8086/7111
EIDE_8086_7010=8086/7010

# uncomment the line below if any driver use the old PCI API's
export PCI_BKWD_COMPAT_MODULE=/lib/dll/pci/pci_bkwd_compat.so

#check if there is the pci device list
if [ ! -r \$PCI_DEVICE_LIST ]; then
    echo "Get PCI device list ..."
    pci-tool -v > \$PCI_DEVICE_LIST
fi

#check if there is the EIDE from qemu device in the list
if grep \$EIDE_8086_7010 \$PCI_DEVICE_LIST > /dev/null
then
    echo "Starting QEMU EIDE block driver ..."
    devb-eide cam quiet blk automount=\$BLK_DEVICE:/:qnx6 &
fi

waitfor /dev/\$BLK_DEVICE 3

if [ ! -e  /dev/\$BLK_DEVICE ]; then
    echo "No block device has been detected"
fi
}

# Script for network device
net-start.sh={
#!/bin/sh
PCI_DEVICE_LIST=/dev/shmem/pci_device.list
STD_NULL=/dev/null

# supported list for the network devices
INTEL_8086_100f=8086/100f
INTEL_8086_100e=8086/100e
REDHAT_NET_VIRTIO=1af4/1000

# uncomment the line below if any driver use the old PCI API's
export PCI_BKWD_COMPAT_MODULE=/lib/dll/pci/pci_bkwd_compat.so

#check if there is the pci device list
if [ ! -r \$PCI_DEVICE_LIST ]; then
    echo "Get PCI device list ..."
    pci-tool -v > \$PCI_DEVICE_LIST
fi

#check if there is the Intel E1000 Ethernet device in the list
if  grep \$INTEL_8086_100f \$PCI_DEVICE_LIST > /dev/null || 
    grep \$INTEL_8086_100e \$PCI_DEVICE_LIST > /dev/null
then
    echo "Starting E1000 Ethernet driver ..."
    io-pkt-v6-hc -d e1000 name=eth,unit=0
    if_up -r 10 -p eth0
    ifconfig eth0 up
fi

if [ ! -e /dev/socket ]; then
    echo "No Network device has been detected"
    exit 0;
else
    echo "Starting qconn debug adapter ..."
    waitfor /dev/ptyp0 4
    waitfor /dev/socket 4
    PATH=\$PATH:/usr/bin qconn port=8000
    
    if [ ! -f /etc/ssh/ssh_host_dsa_key ]; then
        echo "Generating sshd dsa key ..."
        ssh-keygen -q -t dsa -N '' -f /etc/ssh/ssh_host_dsa_key
    fi

    if [ ! -f /etc/ssh/ssh_host_rsa_key ]; then
        echo "Generating sshd rsa key ..."
        ssh-keygen -q -t rsa -N '' -f /etc/ssh/ssh_host_rsa_key
    fi

    if [ ! -f /etc/ssh/ssh_host_ecdsa_key ]; then
        echo "Generating sshd ecdsa key ..."
        ssh-keygen -q -t ecdsa -N '' -f /etc/ssh/ssh_host_ecdsa_key
    fi

    if [ ! -f /etc/ssh/ssh_host_ed25519_key ]; then
        echo "Generating sshd ed25519 key ..."
        ssh-keygen -q -t ed25519 -N '' -f /etc/ssh/ssh_host_ed25519_key
    fi

    # Start ssh server
    echo "Starting sshd service ..."
    /usr/sbin/sshd
    echo "Setting default ip address as $remote_ip"
    ifconfig eth0 $remote_ip
fi
}

# Script for user start
user-start.sh={
#!/bin/sh
if [ -r /etc/startup.sh ]; then
    echo "Executing user startup ..."
    sh /etc/startup.sh &
fi
}

# SSH config
/etc/ssh/sshd_config={
Protocol 2
LoginGraceTime 600
PermitRootLogin yes
PermitEmptyPasswords yes
PermitUserEnvironment yes
ChallengeResponseAuthentication no
# override default of no subsystems
Subsystem       sftp    /usr/libexec/sftp-server
}

# Make some homes
[uid=0 gid=0 perms=0744 type=dir] /root
[uid=0 gid=sshd perms=0700 type=dir] /var/chroot/sshd

/etc/hosts=\${QNX_TARGET}/etc/hosts
/etc/services=\${QNX_TARGET}/etc/services

# Users & groups
[uid=0 gid=0 perms=0644] /etc/passwd = {
root::0:0:Superuser:/root:/bin/sh
sshd:x:15:6:sshd:/var/chroot/sshd:/bin/false
qnxuser:x:1000:1000:QNX User:/home/qnxuser:/bin/sh
}

[uid=0 gid=0 perms=0600] /etc/shadow = {
sshd:*:1231323780:0:0
qnxuser:@S@HZERXjgixvb3157FFeraShhvTVw+10ccUtVUVZbi0fUwpzlzBZFw5gHiFd1XHKit8D39Whe749XAY8fV4P5ANQ==@Y2ZlOTg3M2RhNTM4Y2M2ODY0OWZhODdiNDRkMmU5Nzg=:1468488235:0:0
}

[uid=0 gid=0 perms=0644] /etc/group = {
root:x:0:root
sshd:x:6:
qnxuser:x:qnxuser
}

[uid=0 gid=0 type=link] /var/db=/tmp
[uid=0 gid=0 type=link] /var/run=/tmp
[uid=0 gid=0 type=link] /var/log=/tmp
# [type=link] /tmp=/dev/shmem
# [type=link] /var/log=/tmp
# [type=link] /var/run=/dev/shmem
# [type=link] /var/db=/dev/shmem
[uid=0 gid=0 type=link] /tmp=/dev/shmem
[uid=0 gid=0 type=link] /var/log=/tmp
[uid=0 gid=0 type=link] /var/run=/dev/shmem
[uid=0 gid=0 type=link] /var/db=/dev/shmem


# Binary executables
cat
chmod
chown
coreinfo
cp
dd
dloader
date
dumper
devb-eide
devc-pty
devc-ser8250
df
env
find
ifconfig
if_up
io-pkt-v6-hc
ksh
ldd
less
ln
ls
mkdir
mount
mv
on
pci-server
pci-tool
pidin
pipe
qconn
random
rm
rtc
shutdown
slay
sleep
slog2info
slogger2
sync
umount
uname
use
vi
waitfor
tty
/usr/sbin/fs-nfs3=fs-nfs3
/usr/bin/fsysinfo=fsysinfo
/usr/bin/grep=grep
/usr/bin/ping=ping
/usr/bin/scp=scp
/usr/bin/ssh-keygen=ssh-keygen
/usr/bin/ssh=ssh
/usr/sbin/sshd=sshd
/usr/sbin/tcpdump=tcpdump
/usr/bin/tee=tee
/usr/sbin/mq=mq
/usr/sbin/mqueue=mqueue
/usr/bin/netstat=netstat
/usr/bin/pdebug=pdebug
/usr/sbin/route=route
/usr/bin/touch=touch
/usr/libexec/sftp-server=\${QNX_TARGET}/x86_64/usr/libexec/sftp-server
EOF
