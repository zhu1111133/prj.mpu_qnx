#!/bin/bash
#######################################################################
# Copyright (c) 2018 Bosch Ltd.
# This software release is preview software and not a released  product
# version. It is provided to you for evaluation and testing purposes.
# You are hereby granted a non-transferable, non-sublicenseable,
# temporary right to use the preview software release for the
# aforementioned purpose only. You are prohibited from using the
# results generated during evaluation and/or testing in applications
# without the benefit of your own quality assurance testing, and are
# likewise barred from forwarding the said resultsto third parties for
# applications. In the event that you deploy the preview software for
# testing a series production product, you shall be responsible to
# verify the results with the use of series products in each case and
# with suitable scope.
# You are prohibited from distributing, modifying and/or adapting,
# reverse assembling or reverse compiling the preview software,  or to
# translate it by any other means. You are only entitled to make copies
# of the preview software as may be required for reasonable and
# sufficient evaluation and/or testing. 
# Bosch shall retain all rights and title in the preview software and
# documentation (including but not limited to copyright, patents,
# trademarks and other intellectual property rights).
# You have consented to provide Bosch with feedback regarding the use of
# preview software, in particular with respect to new features in a
# manner suitably clear and comprehensible to Bosch.
# THIS PREVIEW SOFTWARE IS PROVIDED "AS IS" WITHOUT ANY EXPRESS OR
# IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE IMPLIED
# WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE.
# IN NO EVENT SHALL Bosch BE LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL,
# SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT
# LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS OF USE,
# DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON
# ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR 
# TORT (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF
# THE USE OF THIS PREVIEW SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY
# OF SUCH DAMAGE, EXCEPT AS EXPRESSLY REQUIRED BY MANDATORY LAW.
#######################################################################
# Script to create a QNX file system disk image using an installation
# of QNX at $HOME/qnx700.
# Note that this image is designed for testing.
#
# It will attempt to create an image using the safety kernel, if this is not
# available it will fall back to the 'normal' smp kernel.
# If you wish to make a larger second partition search for "file_part_size"
# and modify the assigned value, which is the size in 512 byte sectors.
# All library files and executables for this test system are in the boot
# partition and hence are essentially read-only.
# The majority of the set-up is in the build file for the boot partition
# starting at "cat > boot.build << EOF"
# Hint: to make it easier to read and modify these embedded sections you
# can temporarily comment-out this starting line, so enabling syntax
# highlighting and folding if your editor supports it in the ensuing lines.

# Parameters passed to the script
image=${1:-"/export/vm/qnx/qnx-qemu.img"}
target_hw=${2:-"vm_x86_64"}
remote_ip=${3:-"192.168.56.50"}
verbose=${4:-0}

# Current directory
CUR_DIR="$( cd "$( dirname "${BASH_SOURCE[0]}" )" >/dev/null 2>&1 && pwd )"
# Path to the test framework configuration file
test_framework_cfg_dir="$CUR_DIR/../.."
. $test_framework_cfg_dir/test_framework_cfg.sh 
# Call the framework configuration
TestframeworkCFG_PRJ_setup_variables


PROCESSOR="x86_64"

TestframeworkCFG_GEN_setup_QEMU

# Check the that the target HW is x86_64 - if not, exit with error message
if [ "$target_hw" != "vm_x86_64" ] ; then
    COMMONTOOLS_error_exit "target hardware \"$target_hw\" is not supported"
fi

# If the image exists, remove it
if [ -e $image ] ; then
    rm -f $image
else
    mkdir -p $image ; rmdir $image
fi

# Set up the QNX environment - if not possible, exit with error message
if [ "$(whoami)" == "root" ] || [ "$(whoami)" == "developer" ]; then
    # setting up compiler
    . qnxsdp-env.sh > /dev/null
    #source /home/user/.conan/data/qnx-sdk/7.1.0-platform-20210215-v1/vrte-ci/tools/package/cb054d0b3e1ca595dc66bc2339d40f1f8f04ab31/qnxsdp-env.sh
    if [ "$?" -ne 0 ]; then
        COMMONTOOLS_error_exit "QNX installation not found, aborting...
        
        You need a QNX tool-chain install at $HOME/qnx700
        Please install your QNX system first, or if you
        already have one, then please create a symbolic link
        at $HOME/qnx700 pointing to your installation folder"
    fi
else 
    . $qnxsdkroot/qnxsdp-env.sh
fi

# Use of the "safety" kernel suspended for now
if [ -r $QNX_TARGET/x86_64/boot/sys/procnto-smp-instr-safetySUSPENDED ]; then
    qnx_kernel=procnto-smp-instr-safety
elif [ -r $QNX_TARGET/x86_64/boot/sys/procnto-smp-instr ]; then
    qnx_kernel=procnto-smp-instr
else
    COMMONTOOLS_error_exit "QNX installation not found, aborting...
    
    You need a QNX tool-chain install at $HOME/qnx700
    Please install your QNX system first, or if you
    already have one, then please create a symbolic link
    at $HOME/qnx700 pointing to your installation folder"
fi

[ -v test_framework_path ] || test_framework_path=$(dirname $0)

echo ""

# Some definitions:
# Size of boot partition in sectors of 512 bytes
# This is where the kernel & compressed root fs is
# Adjust if the file system gets too large
boot_part_size=65536    # Initial value 8MBytes

# Size of partition 1 (writable space) in sectors of 512 bytes
# Here to hold links & the startup script. Adjust if the disk
# is actually to be used for anything
file_part_size=655360     # Initial value 1MByte

# Now the disk description. Sectors and heads are sort of fixed
# cylinders hopefully calculated from the partitions sizes.
sectors=32
heads=64
cylinders=$(((boot_part_size+heads*sectors-1)/heads/sectors+(file_part_size+heads*sectors-1)/heads/sectors+1))

# Where we do the work
script_path="$( cd -- "$(dirname "$0")" >/dev/null 2>&1 ; pwd -P )"
workfolder=$script_path/tmp
mkdir -p $workfolder
cd $workfolder

if [ $verbose -eq 1 ]; then
    echo -e "Creating QNX disk image \"$image\" using QNX kernel\" $qnx_kernel\" ..."
fi

if [[ $QNX_HOST == *"7.0"* ]]; then
    . ../gen_buildfile_qnx_7_0.sh
elif [[ $QNX_HOST == *"7.1"* ]]; then
    . ../gen_buildfile_qnx_7_1.sh
else
    COMMONTOOLS_error_exit "Couldn't determine QNX SDK version."
fi


if ! mkifs boot.build x86_64.bin ; then
    echo Failed to create root filesystem
fi

# Root filesystem & kernel
cat > part.build << EOF
[num_sectors=$boot_part_size]
.boot/x86_64.bin=x86_64.bin
EOF

if ! mkqnx6fsimg part.build boot_part.img ; then
    echo Failed to create boot partition
fi

# Bits of the file system we actually would like to be on disk & potentially writable
# We are allocating space for i18n libraries, which are in fact larger than the rest
# of the system put together!
cat > part.build << EOF
[num_sectors=$file_part_size]
[uid=0 gid=0 type=dir] /
[uid=0 gid=0 type=dir] /etc
[uid=0 gid=0 type=dir] /etc/ssh
[uid=0 gid=0 type=dir] /root
[uid=0 gid=0 type=dir] /var
[uid=0 gid=0 type=dir] /usr
[uid=0 gid=0 type=dir] /usr/bin
[uid=0 gid=0 type=dir] /usr/libexec
[uid=0 gid=0 type=dir] /usr/lib
[uid=0 gid=0 type=dir] /usr/sbin
[uid=0 gid=0 type=dir] /usr/tmp
[uid=0 gid=0 type=dir] /bin
[uid=0 gid=0 type=dir] /sbin
[uid=0 gid=0 type=dir] /lib
EOF

if ! mkqnx6fsimg part.build file_part.img ; then
    echo Failed to create second partition
fi

# Create configuration file for diskimage
# based upon previously defined sizes.
cat > img.cfg << EOF
[cylinders=$cylinders heads=$heads sectors_per_track=$sectors start_at_cylinder=1]
[partition=1 boot=true type=177 num_sectors=$boot_part_size] "boot_part.img"
[partition=2 boot=false type=177 num_sectors=$file_part_size] "file_part.img"
EOF

qnx_target_folder=$QNX_TARGET/x86
if [ ! -d $qnx_target_folder ]; then
    qnx_target_folder=$QNX_TARGET/x86_64
fi

if ! diskimage -o $image -c img.cfg -b $qnx_target_folder/boot/sys/ipl-diskpc1 ; then
    echo Failed to create disk image
fi

# clean up
rm -rf $workfolder

cd - > /dev/null
