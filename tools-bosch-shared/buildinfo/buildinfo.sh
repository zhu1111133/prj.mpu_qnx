#!/bin/bash
#
#####################################################################################################
#
#                    buildinfo.sh
#
#  Copyright Robert Bosch Car Multimedia GmbH 2019. All rights reserved.
#
#####################################################################################################
BUILDINFO_FILE="buildinfo.txt"

if [[ $1 == "add" ]] && [[ "$#" == 3 ]]; then
  KEY="$2"
  VALUE="$3"
  if [[ -f ${BUILDINFO_FILE} ]]; then
    grep ^${KEY}= ${BUILDINFO_FILE} > /dev/null
    if [[ $? = 0 ]]; then
      sed s/^${KEY}=.*/"${KEY}"="${VALUE}"/ ${BUILDINFO_FILE} > tem.txt
      mv -f tem.txt ${BUILDINFO_FILE}
    else
      echo "${KEY}=${VALUE}" >> ${BUILDINFO_FILE}
    fi
  else
    echo "${KEY}=${VALUE}" > ${BUILDINFO_FILE}
  fi
elif [[ $1 == "clear" ]] && [[ "$#" == 1 ]]; then
  rm -f ${BUILDINFO_FILE}
else
  echo "input parameter error"
  echo "USAGE: $0 add KEY1 \"Value1\""
  echo "       $0 clear"
  exit
fi
