#!/bin/bash

#==============================================================================
# C O P Y R I G H T
#------------------------------------------------------------------------------
# Copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
#
# This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
#==============================================================================

# THIS PREVIEW SOFTWARE IS PROVIDED "AS IS" WITHOUT ANY EXPRESS OR
# IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE IMPLIED
# WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE.
# IN NO EVENT SHALL BOSCH BE LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL,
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
if [ "$target_hw" != "vm_x86_64" ] ; then
    echo "ERROR: target hardware \"$target_hw\" is not supported"
    exit 1
fi
if [ -e $image ] ; then
    rm -f $image
else
    mkdir -p $image ; rmdir $image
fi


if [ -r init_tools.sh ] ; then
    . init_tools.sh > /dev/null
else
    echo "ERROR : QNX installation not found, aborting..."
    echo
    echo "You need a a init_tool.sh script downloaded via dependencies"
    echo "You need a QNX tool-chain downloaded via dependencies downloader [Tools:Commercial] qnx-sdk"
    exit 1
fi

if [ -r $QNX_TARGET/x86_64/boot/sys/procnto-smp-instr-safety ]; then
    qnx_kernel=procnto-smp-instr-safety
elif [ -r $QNX_TARGET/x86_64/boot/sys/procnto-smp-instr ]; then
    qnx_kernel=procnto-smp-instr
else
    echo "ERROR : QNX kernel not found, aborting..."
    echo
    echo 'You need either "procnto-smp-instr-safety" or "procnto-smp-instr"'
    echo "in the folder $QNX_TARGET/x86_64/boot/sys/"
    echo "Please install the correct QNX toolchain, or if you"
    echo "already have one, then please create a symbolic link"
    echo "at $HOME/qnx700 pointing to your installation folder"
    exit 1
fi

[ -v test_framework_path ] || test_framework_path=$(dirname $0)

echo ""

# Some definitions:
# Size of boot partition in sectors of 512 bytes
# This is where the kernel & compressed root fs is
# Adjust if the file system gets too large
boot_part_size=32768    # Initial value 8MBytes

# Size of partition 1 (writable space) in sectors of 512 bytes
# Here to hold links & the startup script. Adjust if the disk
# is actually to be used for anything
file_part_size=262144     # Initial value 1MByte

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

echo -e "Creating QNX disk image \"$image\" using QNX kernel\" $qnx_kernel\" ..."

if [[ $QNX_HOST == *"7.0"* ]]; then
    . ../gen_buildfile_qnx_7_0.sh
elif [[ $QNX_HOST == *"7.1"* ]]; then
    . ../gen_buildfile_qnx_7_1.sh
else
    echo "Couldn't determine QNX SDK version."
    exit 1
fi

if ! mkifs boot.build x86_64.bin ; then
    echo Failed to create root filesystem
fi

# 8MByte root filesystem & kernel
cat > part.build << EOF
[num_sectors=$boot_part_size]
.boot/x86_64.bin=x86_64.bin
EOF

if ! mkqnx6fsimg part.build boot_part.img ; then
    echo Failed to create boot partition
fi

# Bits of the file system we actually would like to be on disk & potentially writable
# We are allocating only 1MByte for this, if more is needed at some time then
# we need to adjust not only this file but also disk.cfg.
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
# 10Mbyte disk (each cylinder is 1Mbyte).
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

#############################################################################################################