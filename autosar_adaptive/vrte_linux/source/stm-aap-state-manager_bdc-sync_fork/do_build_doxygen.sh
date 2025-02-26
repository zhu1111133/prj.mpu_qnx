#!/bin/sh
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

PWD=$(pwd)
echo "current path is: ${PWD}"

echo "building HTML documentation"

doxygendir="./_release_doc/doxygen"
logdir="./_log"

[[ -d $doxygendir ]] || mkdir -p $doxygendir
[[ -d $logdir ]]     || mkdir -p $logdir

doxygen ./docs/Doxyfile > ${logdir}/doxygen.log 2>&1

indexfile="${doxygendir}/html/index.xhtml"

if [ -f $indexfile ]
then
  echo "HTML documentation available at $indexfile"
fi

pushd `pwd`
cd $doxygendir/latex/

echo "building pdf documentation"
makefile="Makefile"
if [ -f "$makefile" ]
then
  make > doxygen_pdf.log 2>&1
else
  echo "no $makefile found"
fi

popd
refmanLogFile="${doxygendir}/latex/refman.log"
if [ -f $refmanLogFile ]
then
  cp $refmanLogFile ./_log/refman.log
fi

echo "pdf documentation available at ./docs/stm_doxygen.pdf"
