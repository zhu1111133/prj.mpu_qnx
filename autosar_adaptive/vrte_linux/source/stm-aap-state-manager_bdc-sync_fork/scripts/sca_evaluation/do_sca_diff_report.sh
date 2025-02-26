#!/bin/bash

#==============================================================================
# C O P Y R I G H T
#------------------------------------------------------------------------------
# Copyright (c) 2018-2023 by Robert Bosch GmbH. All rights reserved.
#
# This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
#==============================================================================
echo "Run $0 (date: `date`, user: `whoami`, node: `hostname`)"
set -e
# \brief  Create a SCA diff report from a SCA report located under _DV_quality_qnx_aarch64 to
#         a SCA report under _quality_qnx_aarch64.
#
#         _DV_quality_qnx_aarch64 is supposed to contain reports of the base revision branch
#         while _quality_qnx_aarch64 is of the current branch.
#
#         _DV_quality_qnx_aarch64 can be formed by copying reports of another run
#         on base revision branch, and
#         _quality_qnx_aarch64 is the one produced by the latest run on the active branch.
#
#         Please note that both SCA reports to be compared should be reports of
#         the same SCA configuration. Both from full SCA run or, from run with the same git diff config.
#
#         Start this script from the root of your repository.
#         Example: scripts/sca_evaluation/do_sca_diff_report.sh

REPOSITORY_PATH=${PWD}

cd $REPOSITORY_PATH

. ~/venv/bin/activate
. activate.sh

python $REPOSITORY_PATH/scripts/sca_evaluation/generate_report.py -b $REPOSITORY_PATH/_DV_quality_qnx_aarch64/staticcodeanalysis/vrte_astree_report_xml-report.xml -c $REPOSITORY_PATH/_quality_qnx_aarch64/staticcodeanalysis/vrte_astree_report_xml-report.xml
