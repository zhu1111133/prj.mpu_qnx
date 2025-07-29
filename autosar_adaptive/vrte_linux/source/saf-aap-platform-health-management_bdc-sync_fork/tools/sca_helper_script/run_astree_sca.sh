#!/bin/bash
export SCRDIR=${PWD}
cd ../../
export ROOTDIR=${PWD}

export AI_LICENSE="rb-lic-astree.de.bosch.com@42424"

echo "1. SCA command-line"
echo "2. Extended SCA command-line"
echo "3. SCA GUI"

echo "Enter one of above options: "
read OPTVAR

if [ "${OPTVAR}" -eq "1" ] 
then 
    . activate.sh &&
    cp _build/compile_commands.json ./ &&
    compile_commands_post_process.py &&
    launch_astree_config_prepare.sh &&
    cd _test_qnx_aarch64/ &&
    Update_Sca_dax_data.py ../ &&
    cd .. &&
    pipenv run launch_astree_json_azure.sh --min-severity=9 source &&
    cd ${ROOTDIR} &&
    . ./deactivate.sh &&
    cd ${SCRDIR}
elif [ "${OPTVAR}" -eq "2" ] 
then 
    . activate.sh &&
    cp _build/compile_commands.json ./ &&
    compile_commands_post_process.py &&
    launch_astree_config_prepare.sh &&
    cd _test_qnx_aarch64/ &&
    Update_Sca_dax_data.py ../ &&
    cd .. &&
    pipenv run launch_astree_json_azure.sh --min-severity=All source &&
    cd ${ROOTDIR} &&
    . ./deactivate.sh &&
    cd ${SCRDIR}
elif [ "${OPTVAR}" -eq "3" ] 
then 
    . activate.sh &&
    cp _build/compile_commands.json ./ &&
    compile_commands_post_process.py &&
    launch_astree_config_prepare.sh &&
    cd _test_qnx_aarch64/ &&
    Update_Sca_dax_data.py ../ &&
    cd .. &&
    alauncher --temp-server _test_qnx_aarch64/astree_config.dax &&
    cd ${ROOTDIR} &&
    . ./deactivate.sh &&
    cd ${SCRDIR}
else
    echo Invalid option
fi 

