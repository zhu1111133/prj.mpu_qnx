#!/usr/bin/env bash
set -eux

echo 'Cleaning...'

for exe in $(ls tests/VRTE_UT/scripts/prp_class1_qnx_qemu_x86/VRTEonQNX/exec_*); do
    rm -fr "${exe}"
done
