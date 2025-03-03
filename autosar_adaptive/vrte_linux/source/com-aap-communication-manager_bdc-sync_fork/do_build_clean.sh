#!/bin/bash -e
cat << EOF
**********************************************************************************************************************
*
* COPYRIGHT RESERVED, Robert Bosch GmbH, 2018. All rights reserved.
* The reproduction, distribution and utilization of this document as well as the communication of its contents to
* others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
* All rights reserved in the event of the grant of a patent, utility model or design.
*
**********************************************************************************************************************
EOF
echo   Script:    $(realpath $0)
echo   Date:      $(date)
echo   Node:      $(hostname)
echo   User:      $USER

rm -fR _bin_* _build_*
