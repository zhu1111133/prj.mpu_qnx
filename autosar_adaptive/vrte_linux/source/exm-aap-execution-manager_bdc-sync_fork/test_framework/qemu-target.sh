#!/bin/bash

# first some variables to make the command line clearer
# $1 (first param)   --> target OS to be started (Linux default)
# $2 (second param)  --> target HW to be used (vm-x86_64 default)
# $3 (third param)   --> IP address of the target machine (192.168.56.50 default)
#                    --> the "clean_vm" command if you want to remove all saved images
#                        images will be removed for the os specified in first param
# $4 (fourth param)  --> path to the file where we should log qemu output (qemu.log default)
target_os=${1:-Linux}
target_hw=${2:-"vm-x86_64"}
os_hw_name="${target_os,,}_${target_hw,,}"
remote_ip=${3:-"192.168.56.50"}
mac=52:54:00:12:34:${remote_ip: -2}
log_file=${4:-"/export/vm/$os_hw_name/qemu.log"}
hda="/export/vm/$os_hw_name/${os_hw_name}-vm.img"
backing_file="/export/vm/$os_hw_name/${os_hw_name}-qemu.img"
hd_backing="-b $backing_file"
# Note that the waitstring must be set to exactly what the target will produce on initial boot when it is up
# The string given is what QNX outputs, we've made the Linux vm do the same, although strictly speaking it
# isn't starting a shell at this point.
waitstring="Starting shell ..."
stdparams="-m 1024 -cpu qemu64 -smp 2 -netdev tap,id=t0,ifname=tap0,script=no,downscript=no -device e1000,netdev=t0,mac=$mac -hda "
qemu_cmd="qemu-system-x86_64"
kernel_params=""
external_share="//bosch.com/dfsrb"
share_path="DfsDE/DIV/CAP/Prj/6i_Project/50_exchange/ExM"
localaccess=$HOME/temp_files/localaccess

[ -v test_framework_path ] || test_framework_path=$(dirname $0)

# Attempt to copy a file from $external_path.
# The parameter given is a local absolute path to a file, that
# path is presumed to exist relative to the external location $external_share/$share_path
# This operation will require some credentials if the external location has not been mounted!
# The share is left mounted to save time if it is required again.
copy_from_external_location()
{
    if [ ! -d $localaccess/$share_path ] ; then
        echo "The file or folder \"$1\" is missing in your installation, but it may be copied from $external_share/$share_path."
        echo "To do this requires your windows domain, user name and password, and potentially your local password (for sudo)"
        read -p "Please enter you windows domain : " nt_domain
        read -p "Please enter your windows user name : " nt_login
        read -rsp "Please enter your windows password : " nt_password
        echo
        mkdir -p $localaccess
        if sudo mount -t cifs $external_share $localaccess -o username=$nt_login,password=$nt_password,domain=$nt_domain; then
            if ! waitfor -t 60 $localaccess/$share_path ; then
                echo "ERROR: Cannot find \"$share_path\" at \"$external_share\""
                return 1
            fi
        else
            echo "ERROR: Cannot access \"$external_share\" with those credentials"
            return 1
        fi
    fi
    echo "Attempting to copy \"$1\" from external location.."
    # First, delete the file/folder or create the folder path if it does not exist
    if [ -e $1 ] ; then
        rm -rf $1
    else
        mkdir -p $1; rmdir $1
    fi
    # Now copy the file (or folders)
    if cp -r $localaccess/$share_path$1 $1 ; then
        echo "Success"
        return 0
    else
        echo "ERROR: Copy Failed."
        return 1
    fi
}

clean_vm()
{
    echo "    - $hda"
    rm -f $hda
    echo "    - $hda.copy"
    rm -f $hda.copy
}

create_vm()
{
    echo "Creating snapshot"
    # If the backing file is not present, copy from external location or create using the script (QNX)
    if [ ! -r $backing_file ] ; then
        if [ "$target_os" = "QNX" ] ; then
            # we make the backing file locally using the script
            echo "Creating initial file system for QNX on $target_hw"
            if ! $test_framework_path/make-qnx-image.sh $backing_file $target_hw ; then
                echo "ERROR: Could not create the file system image!"
                exit 1
            fi
        else
            echo "Copying the file system image from external location"
            if ! copy_from_external_location $backing_file ; then
                echo "ERROR: Could not copy the file system image!"
                exit 1
            fi
        fi
    fi
    # create file of correct format and capacity
    qemu-img create -f qcow2 $hd_backing $hda
    # start a detached tmux session
    tmux new-session -d -s tmpsess
    # send command to session to start qemu, output to a log file
    tmux send-keys -t tmpsess "$qemu_cmd $stdparams$hda $kernel_params -nographic > $log_file" Enter
    # sleep for one second to make sure log file exists
    echo Booting target for the first time...
    
    sleep 3s

    # Wait until the login prompt is written to the log file, maximum 30 seconds
    ( timeout 60 tail -f -n0 $log_file & ) | grep -q "$waitstring"
    if [ $? -ne 0 ]; then
        echo "WARNING: snapshot creation timed out, test runtime will not be optimal."
    fi
    sleep 0.5
    # Send keys to save the vm and exit qemu
    tmux send-keys -t tmpsess C-a c savevm Enter q Enter
    tmux send-keys -t tmpsess exit Enter
    # attach and wait for tmux session to terminate
    # we are doing this through xterm in the iconic mode
    # so shell output doesn't look distorted
    xterm -iconic -e "tmux attach -t tmpsess"
    echo "Snapshot created"
}

run_vm()
{
    echo Booting QEMU from stored snapshot $hda
    # Actually boot from a copy so we don't change anything,
    cp $hda $hda.copy
    # We use the saved vm
    $qemu_cmd -loadvm 1 $stdparams$hda.copy -display none &
    qemupid=$!
    echo $qemupid > /export/qemupid
    echo qemu pid=$qemupid
    if [ "$target_os" = "Linux" ]; then
        # There is an issue with nfs mounts in saved vms, need to specifically mount each time.
        # This problem doesn't seem to occur with QNX.
        echo "Mounting share.."

        # Check the network connection(ssh) is successful, if not retry for 10 iteration
        counter=10
        while ! ssh -fqo ConnectTimeout=2 root@$remote_ip "echo > /dev/null"
        do
            counter=$((counter-1))
            if [ $counter -gt 0 ]
            then
                echo "waiting for remote host to come up.."
                sleep 2s
            else
                # not sure if it's good idea to print error message here, so not doing this
                break
            fi
        done
        ssh root@$remote_ip "mkdir -p /nfs; ln -fs /nfs/_test_bin_qnx_x86_64 /_test_bin_qnx_x86_64 ; mount 192.168.56.1:/export/nfs /nfs"
    fi
    echo Target started at $remote_ip
}

case "$3" in
    "clean_vm" )
        clean_vm
        exit 0
        ;;
    * )
        # Default option (catching errors).
        if ! [[ "$3" =~ ^[0-9]{1,3}\.[0-9]{1,3}\.[0-9]{1,3}\.[0-9]{1,3}$ ]]; then
            echo "The \"$3\" is not a supported parameter (\"clean_vm\", or IPv4 address)"
            echo "Please check your command line parameters"
            exit 1
        fi
        ;;
esac

echo "$target_os $target_hw target"
# set the qemu according to hardware
if [ "$target_hw" = "vm_aarch64" ] ; then
    # Need a different qemu
    qemu_cmd="qemu-system-aarch64"
    # If target_os is Linux-aarch64 we must set things differently:
    if [ "$target_os" = "Linux" ]; then
        # Need a different waitstring
        waitstring="qemuarm64 /dev/ttyAMA0"
        # Need a kernel
        kernel=/export/vm/${os_hw_name}/${os_hw_name}-bzImage
        # Need different parameters
        stdparams="-m 1024 -smp 2 -netdev tap,id=net0,ifname=tap0,script=no,downscript=no\
            -device virtio-net-device,netdev=net0,mac=$mac\
            -device virtio-blk-device,drive=disk0\
            -device virtio-rng-pci\
            -machine virt\
            -cpu cortex-a57\
            -serial mon:stdio\
            -drive id=disk0,if=none,file="
        kernel_params="-kernel $kernel -append \"root=/dev/vda1 rw highres=off ip=$remote_ip::192.168.56.1:255.255.255.0 console=ttyAMA0,38400 raid=noautodetect fastboot\""
        # Check to see that the kernel exists, if not, copy from external location
        if [ ! -r $kernel ] ; then
            echo "Copying Linux kernel for aarch64 from external location"
            if ! copy_from_external_location $kernel ; then
                echo "ERROR: Could not copy the kernel!"
                exit 1
            fi
        fi
    fi
fi
if [ ! -r $hda ]; then
    create_vm
    sleep 2s
fi
run_vm

#############################################################################################################
