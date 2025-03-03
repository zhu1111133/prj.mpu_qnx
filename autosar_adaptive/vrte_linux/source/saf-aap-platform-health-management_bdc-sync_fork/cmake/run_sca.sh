#!/bin/bash 

# Fail if any command fails
set -e

# Arguments:
#  $1 :
#     The name of the component to check  or
#     "diff" to check changed files compared to develop or
#     empty to check all files
#
# Example:
#   ./run_sca watchdog
Green='\e[1;32m'
Color_Off='\e[1;0m'

. activate.sh
# Remove last results, to make sure the analysis is invoked again
rm -rf _test_qnx_aarch64 || true
cp _build/compile_commands.json ./

if [ -z "$1" ]
then
    # Do not edit the generated compile_commands.json
    # Include everything into analysis scope
    echo -e "${Green}Checking SCA Warnings with complete analysis scope${Color_Off}"
elif [ "$1" == "diff" ] 
then
    # Edit compile_commands.json to only include files that changed compared to develop-vrte
    git fetch origin develop-vrte || true
    changedFiles=$(git diff origin/develop-vrte --name-only)
    echo -e "${Green}Checking SCA Warnings for changed files compared to develop-vrte${Color_Off}"
    echo -e "${Green}Changed files:${Color_Off}"
    echo -e "$changedFiles"
    if [ -z "$changedFiles" ]
    then
        echo -e "${Green}There are no files that changed compared to origin/develop-vrte.${Color_Off}"
        echo -e "${Green}Nothing to analyse.${Color_Off}"
        exit 0
    fi
    python3 cmake/compile_commands_editor.py $changedFiles

else
    echo "Checking SCA Warnings for files in component $1"
    # Edit compile_commands.json to only include files for component $1
    python3 cmake/compile_commands_editor.py $1
fi

if [ ! -s compile_commands.json ]; then
    echo -e "${Green}Nothing to analyse in the current scope.${Color_Off}"
    echo -e "${Green}Note that this is also the case if only header files are in scope or if your cmake run excluded components
for which you are trying to run the SCA anylsis.${Color_Off}"
    exit 0
fi

compile_commands_post_process.py > /dev/null
launch_astree_config_prepare.sh > /dev/null
cd _test_qnx_aarch64/
Update_Sca_dax_data.py ../ > /dev/null
cd ..

launch_astree_json_azure.sh --min-severity=All "source include"

# Prints the warnings from the generated txt report, skipping any files that are not in analysis scope
echo -e "\n\n\033[1mAnalysis Result: \033[0m"

if [ -z "$1" ]
then
    python3 cmake/sca_report_parser.py --reportPath _test_qnx_aarch64/vrte_astree_report_text-report.txt
elif [ "$1" == "diff" ]
then
    python3 cmake/sca_report_parser.py --reportPath _test_qnx_aarch64/vrte_astree_report_text-report.txt --files "$changedFiles"
else
    python3 cmake/sca_report_parser.py --reportPath _test_qnx_aarch64/vrte_astree_report_text-report.txt --compPrefix "$1"
fi
