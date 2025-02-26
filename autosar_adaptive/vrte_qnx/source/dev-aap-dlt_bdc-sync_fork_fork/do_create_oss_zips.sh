#!/bin/bash -e
# **********************************************************************************************************************
# *                                                                                                                    *
# * COPYRIGHT RESERVED, Robert Bosch GmbH, 2019. All rights reserved.                                                  *
# * The reproduction, distribution and utilization of this document as well as the communication of its contents to    *
# * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.     *
# * All rights reserved in the event of the grant of a patent, utility model or design.                                *
# *                                                                                                                    *
# **********************************************************************************************************************

cat << EOF
**********************************************************************************************************************
*                                                                                                                    *
* COPYRIGHT RESERVED, Robert Bosch GmbH, 2019. All rights reserved.                                                  *
* The reproduction, distribution and utilization of this document as well as the communication of its contents to    *
* others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.     *
* All rights reserved in the event of the grant of a patent, utility model or design.                                *
*                                                                                                                    *
**********************************************************************************************************************
EOF

echo -e "Script:\t"    $0
echo -e "Date:\t"      $(date)
echo -e "Node:\t"      $(hostname)
echo -e "User:\t"      $USER
echo

# set the path where the zips shall be stored
if [ -z $1 ]; then
	ZIP_PATH=_oss_zip
else
	ZIP_PATH=$1
fi

echo "Adding tools into path ..."
. init_tools.sh

echo "Creating zips into folder: ${ZIP_PATH}"
cmake -DOUT_PATH="${ZIP_PATH}" -P CMakeLists_OSS.txt
