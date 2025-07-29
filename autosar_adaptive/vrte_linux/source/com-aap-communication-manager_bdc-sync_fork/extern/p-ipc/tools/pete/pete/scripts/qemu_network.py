# **********************************************************************************************************************
# *                                                                                                                    *
# * COPYRIGHT RESERVED, Robert Bosch GmbH, 2022. All rights reserved.                                                  *
# * The reproduction, distribution and utilization of this document as well as the communication of its contents to    *
# * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.     *
# * All rights reserved in the event of the grant of a patent, utility model or design.                                *
# *                                                                                                                    *
# **********************************************************************************************************************
"""
Module with CLI to...
- check & set up a tap network for qemu

Python port of the legacy bash scripts with some improvements.
"""

import argparse
import getpass
import re
import subprocess
from subprocess import run
import sys

# Max. no. of VMs we create taps for
MAX_VMS = 4
# Name of the bridge to connect the VMs
BRIDGE_IF = "br0"
# Base IP address for the VM network
IP_BASE = "192.168.111"
# First VM IP to be assigned, rest following are assigned sequentially
VM_IP_START = 10
# IP used to access the host inside of the VMs
HOST_IP = f"{IP_BASE}.1"
# List of VM IPs with index as machine id
VM_IPS = []
for i in range(VM_IP_START, VM_IP_START + MAX_VMS):
    VM_IPS.append(f"{IP_BASE}.{i}")
assert not any(x == HOST_IP for x in VM_IPS), "VM IPs must not overlap with host IP"
# VM tap names get the id from their last IP octet
VM_TAPS = []
for i in range(VM_IP_START, VM_IP_START + MAX_VMS):
    VM_TAPS.append(f"tap{i}")

# All other things we only require in this module
# TODO: enp0s8 not required, is it?
# If we wanted internet access on the VMs we would use the real NIC and not a stub!
_all_other_devices = [BRIDGE_IF, "tap0"]  # ,"enp0s8"]


def check_tap_network(machines_cnt: int):
    """
    Check how if the tap network is configured appropriately for qemu.

    :param machines_cnt: How many machines should be set up
    """
    # ifconfig
    result = run("ifconfig", stdout=subprocess.PIPE)
    ifconfig_devices = re.findall(r"(\w+): ", result.stdout.decode('utf-8'))
    if not all(item in ifconfig_devices for item in (_all_other_devices + VM_TAPS[:machines_cnt])):
        return 0
    # brctl
    result = run(f"brctl show {BRIDGE_IF}".split(" "), stdout=subprocess.PIPE)
    brctl_taps = re.findall(r"(tap\d+\d?)", result.stdout.decode('utf-8'))
    if not all(item in brctl_taps for item in VM_TAPS[:machines_cnt]):
        return 0
    return 1


def clear_tap_network():
    """
    Reset the settings applied by this script.

    Must be run with root privileges.
    """
    if getpass.getuser() != "root":
        raise Exception("Reset of tap network must be run as root.")
    for dev in (_all_other_devices + VM_TAPS):
        cmd = f"ip link delete {dev}"
        res = run(cmd.split(" "), stderr=subprocess.PIPE)
        stderr = res.stderr.decode('utf-8')
        if stderr and "Cannot find" not in stderr:
            raise Exception(f"Unexpected error output for cmd {cmd}: f{stderr}")


def setup_tap_network(machines_cnt: int, user: str):
    """
    Set up a network with a bridge and multiple tap devices.

    Must be run with root privileges.

    :param machines_cnt: How many machines should be set up
    :param user: The user for which the network will be set up
    """
    if getpass.getuser() != "root":
        raise Exception("Setup of tap network must be run as root.")
    # Create a bridge and configure its address
    # TODO: Do we need to do something for scapy setup here?
    run(f"brctl addbr {BRIDGE_IF} down".split(" "))
    run(f"ip addr add {IP_BASE}.1/24 broadcast {IP_BASE}.255 dev {BRIDGE_IF}".split(" "))
    run(f"ip link set {BRIDGE_IF} address 5e:5e:c9:a7:21:55".split(" "))
    run(f"ip link set {BRIDGE_IF} up".split(" "))
    # Create the qemu tap devices and add them to the bridge
    for tap in VM_TAPS[:machines_cnt]:
        run(f"ip tuntap add dev {tap} mode tap user {user}".split(" "))
        run(f"ip link set {tap} up".split(" "))
        run(f"brctl addif {BRIDGE_IF} {tap}".split(" "))
    # Create enp0s8 and add it to the bridge
    # run(f"tunctl -t enp0s8 -u {user}".split(" "), stdout=subprocess.DEVNULL)
    # run("ifconfig enp0s8 0.0.0.0 down".split(" "))
    # run(f"brctl addif {BRIDGE_IF} enp0s8".split(" "))
    # run("ifconfig enp0s8 0.0.0.0 up".split(" "))
    # Set up tap0 & restart it
    run("ip tuntap add dev tap0 mode tap".split(" "))
    run("ip link set tap0 up".split(" "))
    run(f"ifconfig tap0 {HOST_IP} netmask 255.255.255.0".split(" "))
    run("ifconfig tap0 down".split(" "))
    run("ifconfig tap0 up".split(" "))


if __name__ == "__main__":
    # Set up & parse configurable arguments
    parser = argparse.ArgumentParser(
        description="qemu_utils - Support for qemu tap network setup & other things.",)
    # formatter_class=RawTextHelpFormatter)
    parser.add_argument("-u", "--user", metavar="<name>", required=True,
                        help="User for tap access.")
    parser.add_argument("-m", "--machines", metavar="<count>", type=int,
                        default=1, choices=[1, 2, 3, 4],
                        help="No. of machines required for the network.")
    parser.add_argument("-c", "--clear", action="store_true",
                        help="Just clear the network settings and don't do setup.")
    args = parser.parse_args(sys.argv[1:])

    clear_tap_network()
    if not args.clear:
        setup_tap_network(args.machines, args.user)
