#!/bin/bash

####################################################################################################
# \file
#
# \brief  Do a complete SCA run including filtering of compile_commands.json for a set of
#         filenames specified in the folder diff.txt which is located in root of your repo.
#
#         Generate diff.txt in the root of your repo for all touched files by a PR via:
#         git diff --name-only <<base commit hash>> <<commit hash of your PullRequest>> > diff.txt
#
#         Start this script from the root of your repository.
#         Example: tools/sca_evaluation/do_sca.sh
#
#         Optional parameters:
#
#         -b = Do base check (create a single report and rename it to DV_quality_qnx_aarch64
#              Default is OFF, this means per default a Diff-Report will be generated
#
# \copyright  (c) 2023 Robert Bosch GmbH. All rights reserved.
####################################################################################################

REPOSITORY_PATH=${PWD}

####################################################################################################
# Help                                                                                             #
####################################################################################################
Help()
{
   # Display Help
   echo "Script for SCA-Evaluation, especially to check if a pull request increases or decreases the amount of SCA warnings."
   echo "Call it from the root of your repository."
   echo ""
   echo "Example: tools/sca_evaluation/do_sca.sh -b -B <base commit hash> -P <commit hash of pull request>"
   echo ""
   echo "The script filters the compile_commands.json with the content of a file diff.txt which must be located"
   echo "in your root folder."
   echo "If you specify both parameters -B and -P then the file diff.txt will be generated from a git diff between"
   echo "base commit hash and pull request commit hash."
   echo "If you set the option -b then a base SCA report will be generated and the result folder will be renamed"
   echo "to 'DV_quality_qnx_aarch64'."
   echo "If you do not set the option -b then a difference report will be generated. The difference report will"
   echo "be generated between an existing folder 'DV_quality_qnx_aarch64' and the SCA report of the current content"
   echo "of your files."
   echo "If you set no option, an existing diff.txt will be used for filtering."
   echo "If you set no option and no diff.txt is existing, the diff report will be made for all files."
   echo
   echo "Syntax: do_sca.sh [-b|B|P|h|v|A]"
   echo "options:"
   echo "b     Do a base report (If this option is not set, then do a difference report). Syntax: -b"
   echo "B     Specifies the base commit hash. Syntax: -B <commit hash>"
   echo "P     Specifies the pull request commit hash. Syntax: -P <commit hash>"
   echo "h     Print this help"
   echo "v     Print version number"
   echo "A     Automatic mode for git diff. Compares HEAD^ with HEAD. Makes only sense for a difference report if your PR is directly child of your BASE"
   echo "      Hint: For generating the base report you have still to use options 'B' and 'P' instead of 'A'"
   echo "      (in case of option 'A' the options 'B' and 'P' are not necessary and will be ignored if they are present.)"
   echo
}

####################################################################################################
# Version                                                                                          #
####################################################################################################
Version()
{
    # Display VersionInfo
    #
    # V1.1: - Automatic git diff option added
    #       - use filter4astree.py to filter out Unittest-Files

    echo "do_sca.sh V1.1"
}

####################################################################################################
# Main                                                                                             #
####################################################################################################

# Specifies the severity
SEVERITY=All

# Set the following variable to 0 if you want to suppress filtering the report
DO_FILTER=1

# the following variables will be set automatically
DO_DIFF_REPORT=0
RENAME_QUALITY_REPORT=0
PR_COMMIT_HASH_AVAILABLE=0
GENERATE_DIFF_TXT=0
BASE_COMMIT_HASH="none"
PR_COMMIT_HASH="none"
DO_BASE_CHECK=0
AUTO_DIFF=0

while getopts bB:P:hvA opt
do
   case $opt in
       b) DO_BASE_CHECK=1;;
       B) BASE_COMMIT_HASH=$OPTARG;;
       P) PR_COMMIT_HASH=$OPTARG;;
       h) Help
          exit;;
       v) Version
          exit;;
       A) AUTO_DIFF=1;;
   esac
done

if [[ $BASE_COMMIT_HASH != "none" ]]
then
    BASE_COMMIT_HASH_AVAILABLE=1
fi

if [[ $PR_COMMIT_HASH != "none" ]]
then
    PR_COMMIT_HASH_AVAILABLE=1
fi

if [[ $BASE_COMMIT_HASH_AVAILABLE == 1 && $PR_COMMIT_HASH_AVAILABLE == 1 ]]
then
    GENERATE_DIFF_TXT=1
else
    GENERATE_DIFF_TXT=0
fi

if [ 1 == $AUTO_DIFF ]
then
   BASE_COMMIT_HASH=$(git rev-parse HEAD^)
   PR_COMMIT_HASH=$(git rev-parse HEAD)
   GENERATE_DIFF_TXT=1
fi

echo "DO_BASE_CHECK = $DO_BASE_CHECK"
echo "GENERATE_DIFF_TXT = $GENERATE_DIFF_TXT"
echo "BASE_COMMIT_HASH = $BASE_COMMIT_HASH"
echo "PR_COMMIT_HASH = $PR_COMMIT_HASH"

if [ 1 == $DO_BASE_CHECK ]
then
	DO_DIFF_REPORT=0
	RENAME_QUALITY_REPORT=1
else
	DO_DIFF_REPORT=1
	RENAME_QUALITY_REPORT=0
fi

export AI_LICENSE="rb-lic-astree.de.bosch.com@42424"
cd $REPOSITORY_PATH

if [ 1 == $GENERATE_DIFF_TXT ]
then
   git diff --name-only $BASE_COMMIT_HASH $PR_COMMIT_HASH > diff.txt
   if [ 0 != $? ]
   then
      echo "git diff failed. Maybe you forgot to update the commit hashes ?"
      exit
   fi
fi

. activate.sh
python tools/compile_commands/filter4astree.py
cp _build/compile_commands_astree.json ./compile_commands.json
compile_commands_post_process.py

if [ 1 == $DO_FILTER ]
then
   echo "==> running filter_for_diff_txt.py <=="
   python $REPOSITORY_PATH/tools/sca_evaluation/filter_for_diff_txt.py
fi

launch_astree_config_prepare.sh
cd _test_qnx_aarch64/
Update_Sca_dax_data.py ../
cd ..
launch_astree_json_azure.sh --min-severity=$SEVERITY "src libs"

echo "REPOSITORY_PATH       = " $REPOSITORY_PATH
echo "SEVERITY              = " $SEVERITY
echo "DO_FILTER             = " $DO_FILTER
echo "DO_BASE_CHECK         = " $DO_BASE_CHECK
echo "DO_DIFF_REPORT        = " $DO_DIFF_REPORT
echo "RENAME_QUALITY_REPORT = " $RENAME_QUALITY_REPORT
echo ""
echo "Report:"
echo ""

if [ 0 == $DO_DIFF_REPORT ]
then
   # single report
   python $REPOSITORY_PATH/tools/sca_evaluation/generate_report.py -b $REPOSITORY_PATH/_quality_qnx_aarch64/staticcodeanalysis/vrte_astree_report_xml-report.xml

   if [ 1 == $RENAME_QUALITY_REPORT ]
   then
      rm -fr DV_quality_qnx_aarch64/
      mv _quality_qnx_aarch64/ DV_quality_qnx_aarch64
   fi

else
   # difference report
   python $REPOSITORY_PATH/tools/sca_evaluation/generate_report.py -b $REPOSITORY_PATH/DV_quality_qnx_aarch64/staticcodeanalysis/vrte_astree_report_xml-report.xml -c $REPOSITORY_PATH/_quality_qnx_aarch64/staticcodeanalysis/vrte_astree_report_xml-report.xml
fi
