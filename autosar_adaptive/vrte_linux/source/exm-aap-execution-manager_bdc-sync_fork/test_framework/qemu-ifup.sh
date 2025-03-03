#! /bin/sh

# Script to bring a network tap devices for qemu up.
# Notice bash is required as we are using "let".
# Note that this is designed to be run at power-on from
# systemd. One TAP is provided for each qemu allowed in the
# system concurrently. The number of concurrent instances
# allowed is defined here (up to 32):
concurrent_qemus=1
# Note that the scripts to control qemu initialisation must
# scan this file for the above definition and make sure that
# each instance is mapped to a different TAP device.
# If more than one qemu is allowed, we use a bridge so that
# they may talk to each other.
if [ $concurrent_qemus -gt 32 ]; then
  concurrent_qemus=32
fi
if [ $concurrent_qemus -eq 1 ]; then
    # Create a single tap device
    ip tuntap add dev tap0 mode tap
    ip addr add 192.168.56.1/24 broadcast 192.168.56.255 dev tap0
    ip link set tap0 address 5e:5e:c9:a7:21:55
    ip link set tap0 up
else
    # Create a bridge and two or more tap devices
    brctl addbr br0
    ip addr add 192.168.56.1/24 broadcast 192.168.56.255 dev br0
    ip link set br0 address 5e:5e:c9:a7:21:55
    ip link set br0 up
    max=$((concurrent_qemus-1))
    for i in `seq 0 $max` ; do
    ip tuntap add dev tap$i mode tap
        ip link set tap$i up
        brctl addif br0 tap$i
    done
fi
