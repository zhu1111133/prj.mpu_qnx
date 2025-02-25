#!/bin/bash
#####################################################################################################
#
#                    replace_autosar_hardcode.sh
#
#  Copyright Robert Bosch Car Multimedia GmbH 2019. All rights reserved.
#
#####################################################################################################
if [[ "$#" != 1 ]]; then
  echo "input parameter error"
  echo "USAGE: $0 with relative path of the autosar interface file"
  echo "USAGE: $0 vcu/autosar/bosch/CustomerDiagnostics/SWC.VendorDiagnostics/src/BuildInfo.h"
  exit
fi


WORK_DIR=`pwd`
AUTOSAR_INTEFACE_FILE=${WORK_DIR}/"$1"

if [[ ! -f ${AUTOSAR_INTEFACE_FILE} ]] || [[ ! -f buildinfo.txt ]]; then
  echo "ERROR: Autosar interface file or buildinfo.txt do not exist. Failed to update buildinfo for Autosar."
  exit 1
fi

n=0
while read line
do
  Buildinfo[${n}]=`echo ${line}`
  Val_transfer=$(echo ${Buildinfo[${n}]} |sed -e 's/\//\\\//g')
  Buildinfo[${n}]=${Val_transfer}"|"
  BuildinfoAll="${BuildinfoAll}${Buildinfo[$n]}"
  let n++
done < buildinfo.txt


#sed '/#define BUILD_INFO_TXT/,/#endif/c \
##define BUILD_INFO_TXT \
##endif' ${AUTOSAR_INTEFACE_FILE}  > tmp.h
#mv tmp.h ${AUTOSAR_INTEFACE_FILE}


#sed s/^"#define BUILD_INFO_TXT".*/"#define BUILD_INFO_TXT    \"${BuildinfoAll}\""/ ${AUTOSAR_INTEFACE_FILE} > tmp.h
#mv tmp.h ${AUTOSAR_INTEFACE_FILE}

sed -i s/^"#define BUILD_INFO_TXT".*/"#define BUILD_INFO_TXT    \"${BuildinfoAll}\""/ ${AUTOSAR_INTEFACE_FILE}
sed -i s/^"#define APP_SW_VERSION".*/"#define APP_SW_VERSION    \"${APP_BUILD_ID}\""/ ${AUTOSAR_INTEFACE_FILE}
sed -i s/^"#define BL_SW_VERSION".*/"#define BL_SW_VERSION    \"${BL_BUILD_ID}\""/ ${AUTOSAR_INTEFACE_FILE}
sed -i s/^"#define BM_SW_VERSION".*/"#define BM_SW_VERSION    \"${BM_BUILD_ID}\""/ ${AUTOSAR_INTEFACE_FILE}
sed -i s/^"#define HSM_SW_VERSION".*/"#define HSM_SW_VERSION    \"${HSM_BUILD_ID}\""/ ${AUTOSAR_INTEFACE_FILE}
