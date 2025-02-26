#!/bin/bash -e
#==============================================================================
# C O P Y R I G H T
#------------------------------------------------------------------------------
# Copyright (c) 2018-2021 by Robert Bosch GmbH. All rights reserved.
#
# This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
#==============================================================================
echo "Run $0 (date: `date`, user: `whoami`, node: `hostname`)"

clear

BASE_DIR="$( pwd )"
INPUT_DIR=${1}
DATADIR="${BASE_DIR}/ctc_cov_report"

if [ -z "${INPUT_DIR}" ]
then
    echo "Please input the path to dir which have CTC data"
    exit 1
fi

if [ -d "${DATADIR}" ]
then
    rm -rf ${DATADIR}
fi

mkdir ${DATADIR}

if [ -f "${BASE_DIR}/_misc/codecoverage/ctc/do_set_ctc_env.sh" ]
then
    . ${BASE_DIR}/_misc/codecoverage/ctc/do_set_ctc_env.sh
else
    echo "Please run the script in top dir of STM source"
    exit 1
fi

CTC2DAT=`which ctc2dat 2> /dev/null`
CTCPOST=`which ctcpost 2> /dev/null`
CTC2HTML=`which ctc2html 2> /dev/null`
if [ -d ${CTC2DAT} ] || [ -d ${CTCPOST} ]  || [ -d ${CTC2HTML} ]
then
    echo "Can not find the ctc tool bins"
    exit 1
fi

#collect the cov info
find ${INPUT_DIR} -name "MON.txt" -exec ${CTC2DAT} -i {} -o ${DATADIR}/MON.dat \;
if [ "$?" != "0" ]
then
    echo "collect cov data fails"
    exit 2
fi


#Gen HTML
${CTCPOST} -fd   ${INPUT_DIR}/ALL.sym ${DATADIR}/MON.dat -p - | ${CTC2HTML} -t 80 -nsb -o  ${DATADIR}/CTCHTML
if [ "$?" != "0" ]
then
    echo "Gen HTML report fails"
    exit 3
fi
