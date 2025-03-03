#!/bin/sh
# **********************************************************************************************************************
# *
# * COPYRIGHT RESERVED, Robert Bosch GmbH, 2021. All rights reserved.
# * The reproduction, distribution and utilization of this document as well as the communication of its contents to
# * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
# * All rights reserved in the event of the grant of a patent, utility model or design.
# *
# **********************************************************************************************************************"
set -o errexit
set -o nounset
set -o xtrace

for DEST in _bin_qnx_{aarch64,x86_64}/share/doc/ara-timesync
do
    mkdir -p $DEST
    cp -rL docs/* $DEST/
done
