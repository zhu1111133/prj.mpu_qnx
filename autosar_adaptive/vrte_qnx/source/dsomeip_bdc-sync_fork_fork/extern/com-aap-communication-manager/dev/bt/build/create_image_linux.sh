#!/usr/bin/env bash
set -euxo pipefail

python3 tests/COMMON_BT/scripts/bt_setup.py all -v prp_class1_linux_qemu_x86 -d VRTEonLinux -p system_variant_profiles
