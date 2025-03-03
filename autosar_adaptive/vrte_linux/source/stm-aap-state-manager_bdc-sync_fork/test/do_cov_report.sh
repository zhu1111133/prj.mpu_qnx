#!/bin/bash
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


BASE_DIR="$( cd "$( dirname "${BASH_SOURCE[0]}" )" >/dev/null && pwd )"
OUTOUT_DIR=${BASE_DIR}/_build

if [ -d "${BASE_DIR}/cov_report" ]
then
    rm -rf ${BASE_DIR}/cov_report
fi
mkdir ${BASE_DIR}/cov_report

LCOV=`which lcov 2> /dev/null`
GENHTML=`which genhtml 2> /dev/null`
if [ -d ${LCOV} ] || [ -d ${GENHTML} ]
then
    echo "sudo apt-get install lcov"
    exit -1
fi

#collect the cov info
$LCOV --directory ${OUTOUT_DIR} --capture --output-file ${BASE_DIR}/cov_report/stm.info
if [ "$?" != "0" ]
then
    echo "collect cov data fails"
    exit -2
fi


#filter out
$LCOV --remove ${BASE_DIR}/cov_report/stm.info '/usr/include/*' '_dep_*' 'tests/utest*' 'test/_build/dist/*' --output-file ${BASE_DIR}/cov_report/stm_remove.info
if [ "$?" != "0" ]
then
    echo "filter the cov info fails"
    exit -3
fi

# Get the commit id and put to these info to report

TITLE="StM Coverage Result"
SHA1=`git log --oneline -1 2> /dev/null`
if [ "$SHA1" ]
then
    TITLE=${SHA1}
fi
#Gen HTML report
${GENHTML} -o ${BASE_DIR}/cov_report/ --legend --title "${TITLE}" ${BASE_DIR}/cov_report/stm_remove.info
if [ ! -f "${BASE_DIR}/cov_report/index.html" ]
then
    echo "Genhtml report fails"
    exit -4
fi

