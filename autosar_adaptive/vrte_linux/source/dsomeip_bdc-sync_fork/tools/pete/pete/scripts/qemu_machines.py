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
- start & stop machines (os images are created on demand)
- clear qnx images

Python port of the legacy bash scripts with some improvements.
"""

import argparse
import getpass
import os
import time
from typing import List
import pexpect
import shutil
import subprocess
from subprocess import run
import sys

# TODO: Cannot NFS mount into /home
# For setting this up we probably need other stuff, too.
# Check: /etc/exports, https://www.linuxtechi.com/install-nfs-server-on-ubuntu/
# VMS_DIR = os.path.join(os.environ["HOME"], ".pete/vm/qnx_vm_x86_64/machines")
VMS_DIR = os.path.join("/export/vm/qnx_vm_x86_64/machines")
VM_IMG_DIR = os.path.join(VMS_DIR, "${machine_ip_end}")
NFS_LOCAL_SHARE_DIR = os.path.join(VM_IMG_DIR, "share")
NFS_REMOTE_SHARE_DIR = "/share"

# Stub required due to auto-format
if True:
    # We import pete as a package relative to this script's directory
    script_dir = os.path.dirname(__file__)
    pete_dir = os.path.abspath(os.path.join(script_dir, "..", ".."))
    sys.path.append(pete_dir)
    from pete.lib.token_replacer import TokenReplacer


# We need to support module as well as script mode
if __name__ == "__main__":
    import qemu_network
    import qcow2_qnx_image
else:
    from . import qemu_network
    from . import qcow2_qnx_image

###################################
# Misc. config
###################################

SCRIPT_DIR = os.path.dirname(__file__)
OLD_SCRIPTS_DIR = os.path.join(SCRIPT_DIR, "legacy")
QEMU_TARGET_SCRIPT = os.path.join(OLD_SCRIPTS_DIR, "qemu-target.sh")
QEMU_NETWORK_SCRIPT = os.path.join(SCRIPT_DIR, "qemu_network.py")


###################################
# Qemu config
###################################

# CPU configuration
QEMU_CPU_TYPE = "-cpu qemu64"  # Enable if KVM is not working
# QEMU_CPU_TYPE = "-cpu host -enable-kvm"  # Enable for KVM hardware acceleration
QEMU_CPU_PARAMS = "-smp cpus=2,maxcpus=2,cores=2,threads=1,sockets=1"
QEMU_CPU = f"{QEMU_CPU_TYPE} {QEMU_CPU_PARAMS}"

# Network configuration
MAC_BASE = "52:54:00:12:34"
QEMU_NETWORK_BACKEND = "-netdev tap,id=net0,ifname=${vm_tap},script=no,downscript=no"
QEMU_NETWORK_FRONTEND = f"-device e1000,netdev=net0,mac={MAC_BASE}:${{machine_ip_end}}"
QEMU_NETWORK = f"{QEMU_NETWORK_BACKEND} {QEMU_NETWORK_FRONTEND}"

# Harddrive configuration
QEMU_HDD = "-hda ${qcow2_img_file_path}"

# Full command
QEMU_BOOT_CMD = f"qemu-system-x86_64 -nographic -m 1024 {QEMU_CPU} {QEMU_NETWORK} {QEMU_HDD}"
# HINT: We need display none instead of -nographic, otherwise qemu breaks the terminal's stdin
QEMU_SNAPSHOT_CMD = f"qemu-system-x86_64 -loadvm 1 -display none -m 1024 {QEMU_CPU} {QEMU_NETWORK} {QEMU_HDD}"


def start_vms(machines_cnt: int, daemon: bool = True, check_connection: bool = True):
    """Start the specified no. of VMs."""
    if not qemu_network.check_tap_network(machines_cnt):
        print("Tap network needs to be set up!")
        res = run(f"sudo python3 {QEMU_NETWORK_SCRIPT} -m {machines_cnt} -u {getpass.getuser()}".split(" "))
        if res.returncode != 0:
            raise Exception("Error setting up network.")

    # Check if a disk is available to boot from
    if not os.path.isfile(qcow2_qnx_image.BACKING_QCOW2_FILE_PATH):
        try:
            print("Creating initial disk image...")
            qcow2_qnx_image.create_disk_image()
        except:
            os.remove(qcow2_qnx_image.BACKING_QCOW2_FILE_PATH)
            raise
    # Remember the startup commands and wait with the startup until all snapshots are available
    # If we don't do this, the ifconfigs of the machines might mess up each other
    qemu_cmds: List[str] = []
    for machine_id in range(0, machines_cnt):
        token_replacer = TokenReplacer({
            "${machine_ip_end}": qemu_network.VM_IPS[machine_id].split(".")[-1],
            "${vm_tap}": qemu_network.VM_TAPS[machine_id]})
        img_base_dir = token_replacer.replaceInString(VM_IMG_DIR)
        vm_qcow2_file_path = os.path.join(img_base_dir, "vm.qcow2")
        token_replacer.insertEntry("${qcow2_img_file_path}", vm_qcow2_file_path)
        if not os.path.isfile(vm_qcow2_file_path):
            try:
                os.makedirs(os.path.dirname(vm_qcow2_file_path), exist_ok=True)
                shutil.copy2(qcow2_qnx_image.BACKING_QCOW2_FILE_PATH, vm_qcow2_file_path)
                print(f"Creating initial snapshot for machine {machine_id}...")
                boot_and_create_snapshot(machine_id, vm_qcow2_file_path)
                user_home = os.environ["HOME"]
                run(f"ssh-keygen -f {user_home}/.ssh/known_hosts -R {qemu_network.VM_IPS[machine_id]}".split(
                    " "), stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL)
            except:
                os.remove(vm_qcow2_file_path)
                raise
        qemu_cmd = token_replacer.replaceInString(QEMU_SNAPSHOT_CMD)
        qemu_cmds.append(qemu_cmd)
    # Spawn each machine in a separate process to keep it running
    procs: List[subprocess.Popen] = []
    for machine_id, qemu_cmd in zip(range(0, machines_cnt), qemu_cmds):
        print(f"Starting machine {machine_id} with cmd\n\"{qemu_cmd}\"")
        procs.append(subprocess.Popen(qemu_cmd.split(" "), stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL))
    if check_connection:
        for machine_id in range(0, machines_cnt):
            result = run(f"ping -c 2 -w 20 {qemu_network.VM_IPS[machine_id]}".split(" "), stdout=subprocess.DEVNULL)
            if result.returncode != 0:
                for proc in procs:
                    proc.terminate()
                error_str = f"Ping to {qemu_network.VM_IPS[machine_id]} failed, bad network settings?\n" \
                            "Run the qemu cmd with \"-nographic\" instead of \"-display none\" " \
                            "to try starting the VM manually"
                raise Exception(error_str)


def clear_vms():
    """Remove all VM-related files on the host."""
    shutil.rmtree(VMS_DIR, ignore_errors=True)
    pass


def kill_vms():
    """
    Kill all qemu processes currently running.

    Used when the machines are started in script mode.
    """
    result = run("pgrep qemu-system".split(" "), stdout=subprocess.PIPE)
    pids = result.stdout.decode('utf-8').splitlines()
    for pid in pids:
        os.kill(int(pid), 9)


def boot_and_create_snapshot(machine_id: int, qcow2_file_path: str):
    """Boot the base image and create a snapshot for the VM with given machine_id."""
    token_replacer = TokenReplacer({
        "${machine_ip_end}": qemu_network.VM_IPS[machine_id].split(".")[-1],
        "${vm_tap}": qemu_network.VM_TAPS[machine_id],
        "${qcow2_img_file_path}": qcow2_file_path})
    local_share = token_replacer.replaceInString(NFS_LOCAL_SHARE_DIR)
    os.makedirs(local_share, exist_ok=True)
    qemu_cmd = token_replacer.replaceInString(QEMU_BOOT_CMD)
    qemu = pexpect.spawn(qemu_cmd)
    qemu.logfile = sys.stdout.buffer
    qemu.expect("Starting shell ...", timeout=30)
    # Set up the network configuration
    qemu.sendline("ifconfig eth0 down")
    qemu.sendline(f"ifconfig eth0 {qemu_network.VM_IPS[machine_id]} netmask 255.255.255.0 up")
    qemu.sendline("ifconfig eth0 ip4csum-rx tcp4csum udp4csum tso4")
    qemu.sendline(f"route -n add 224.0.0.0 -netmask 240.0.0.0 {qemu_network.VM_IPS[machine_id]}")
    remote_share = token_replacer.replaceInString(NFS_REMOTE_SHARE_DIR)
    qemu.sendline(f"fs-nfs3 {qemu_network.HOST_IP}:{local_share} {remote_share}")
    qemu.sendline("cd /")
    # Send a dummy command and expect some output to make sure everything is done before storing a snapshot
    qemu.sendline("echo setup done!")
    qemu.expect("\r\nsetup done!")
    # Wait some time to let all the info sink in...
    # For some reason getting the eth's up and running takes longer otherwise
    time.sleep(2)
    # Save a snapshot of the booted machine and quit
    qemu.sendcontrol("a")
    qemu.send("c")
    qemu.expect("(qemu)")
    qemu.sendline("savevm 1")
    qemu.expect("savevm 1")
    # TODO: Check if there really is a snapshot stored now
    # We can do this with 'info snapshots'
    qemu.sendline("q")
    qemu.expect(pexpect.EOF)
    qemu.close()
    if qemu.exitstatus != 0:
        raise Exception("Got an error from qemu while creating the snapshot!")


def run_snapshot(machine_id: int = 0):
    # TODO: Implement for library context
    """Run a snapshot of the VM instead of booting from it."""
    token_replacer = TokenReplacer({
        "${machine_ip_end}": qemu_network.VM_IPS[machine_id].split(".")[-1],
        "${vm_tap}": qemu_network.VM_TAPS[machine_id],
        "${qcow2_img_file_path}": qcow2_qnx_image.BACKING_QCOW2_FILE_PATH})
    qemu_cmd = token_replacer.replaceInString(QEMU_SNAPSHOT_CMD)
    qemu = pexpect.spawn(qemu_cmd)
    qemu.logfile = sys.stdout.buffer
    pass


if __name__ == "__main__":
    # Set up & parse configurable arguments
    parser = argparse.ArgumentParser(
        description="qemu_utils - Support for qemu tap network setup & other things.",)
    # formatter_class=RawTextHelpFormatter)
    parser.add_argument("-nd", "--no-daemon", action="store_true",
                        help="Do not start the machine in the background.")
    parser.add_argument("-m", "--machines", metavar="<count>", type=int,
                        default=1, choices=[1, 2, 3, 4],
                        help="No. of machines to be started.")
    parser.add_argument("-k", "--kill_vms", action="store_true",
                        help="Kill all running VMs.")
    parser.add_argument("-c", "--clear_vms", action="store_true",
                        help="Delete all qemu VM images.")
    args = parser.parse_args(sys.argv[1:])
    if args.clear_vms:
        clear_vms()
    elif args.kill_vms:
        kill_vms()
    else:
        start_vms(args.machines, not args.no_daemon)
