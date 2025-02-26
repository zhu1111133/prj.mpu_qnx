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
# \brief  Do a complete SCA run including filtering of compile_commands.json for a set of
#         filenames specified in the folder '_git_diff_for_sca.txt' which is located in root of your repo.
#
#         Run "scripts/sca_evaluation/do_sca.sh base_revision_hash active_revision_hash" or
#         generate _diff_for_sca.txt in the root of your repo for all touched files by a PR via:
#         git diff --name-only <<base commit hash>> <<commit hash of your PullRequest>> > __git_diff_for_sca.txt
#         Then call "scripts/sca_evaluation/do_sca.sh"
#
#         If no parameter is passed, performs a partial SCA analysis with stored '__git_diff_for_sca.txt'
#         If base revision and PR revision is given, performs a partial SCA analysis
#         If --full is passed, performs a Full SCA Analysis
#
#         Start this script from the root of your repository.
#
#         Example 1: Perform Partial SCA using diff file '__git_diff_for_sca.txt'
#                        scripts/sca_evaluation/do_sca.sh
#
#         Example 2: Perform Partial SCA with diff between develop-vrte and active branch
#                        scripts/sca_evaluation/do_sca.sh develop-vrte HEAD
#
#         Example 3: Perform Partial SCA with diff between two selected commits
#                        scripts/sca_evaluation/do_sca.sh 7c9f73cb5ccf 7a5f17690b4
#
#         Example 4: Perform Full SCA
#                        scripts/sca_evaluation/do_sca.sh --full

REPOSITORY_PATH=${PWD}
SEVERITY=All
DO_FILTER=1
SOURCE_PATHS="src extras libs"

export AI_LICENSE="rb-lic-astree.de.bosch.com@42424"
cd $REPOSITORY_PATH

. ~/venv/bin/activate
. activate.sh
cp _build/compile_commands.json ./
compile_commands_post_process.py

if [ "$#" -ne 0 ] && [ "$1" == "--full" ]
then
   DO_FILTER=0
fi

if [ $# -eq 2 ]
then
   echo "==> running git diff <=="
   git diff --name-only $1 $2 > _git_diff_for_sca.txt
fi

if [ $DO_FILTER = 1 ]
then
   echo "==> Partial SCA <=="
   echo "==> running filter_for_diff_txt.py <=="
   python $REPOSITORY_PATH/scripts/sca_evaluation/filter_for_diff_txt.py
else
   echo "==> Full SCA <=="
fi

launch_astree_config_prepare.sh
cd _test_qnx_aarch64/
Update_Sca_dax_data.py ../
cd ..
launch_astree_json_azure.sh --min-severity=$SEVERITY $SOURCE_PATHS

echo "REPOSITORY_PATH = " $REPOSITORY_PATH
echo "SEVERITY        = " $SEVERITY
echo "SOURCE_PATHS    = " $SOURCE_PATHS
echo "DO_FILTER       = " $DO_FILTER
echo ""
echo "Report:"
echo ""
# activate the following line for generating single report
python $REPOSITORY_PATH/scripts/sca_evaluation/generate_report.py -b $REPOSITORY_PATH/_quality_qnx_aarch64/staticcodeanalysis/vrte_astree_report_xml-report.xml

# activate the following line for generating a difference report
# if necessary adapt the path for the base analysis (-b), depending on where you stored it.
#python $REPOSITORY_PATH/scripts/sca_evaluation/generate_report.py -b $REPOSITORY_PATH/_DV_quality_qnx_aarch64/staticcodeanalysis/vrte_astree_report_xml-report.xml -c $REPOSITORY_PATH/_quality_qnx_aarch64/staticcodeanalysis/vrte_astree_report_xml-report.xml
