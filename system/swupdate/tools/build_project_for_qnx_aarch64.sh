#!/bin/bash
set -eo pipefail

cat << EOF
**********************************************************************************************************************
*                                                                                                                    *
* COPYRIGHT RESERVED, Robert Bosch GmbH, 2020. All rights reserved.                                                  *
* The reproduction, distribution and utilization of this document as well as the communication of its contents to    *
* others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.     *
* All rights reserved in the event of the grant of a patent, utility model or design.                                *
*                                                                                                                    *
**********************************************************************************************************************
EOF

master_soc_ip=10.161.149.184
slave_soc_ip=10.161.149.25

local_path=$(pwd)/
W3_VRTE_PATH=${local_path}/../vrte/
type=A1
build_all_project()
{
cat << EOF
**********************************************************************
              Enter submodule folder and build project.
**********************************************************************
EOF
pushd ${W3_VRTE_PATH} > /dev/null
./do_build.sh -c

{
    ./do_build.sh -v  WAVE3.3_P -b ${type}  || exit 1
    echo "--delete --"
    sshpass -p root ssh  root@${master_soc_ip} "rm -rf /opt/app"
    sshpass -p root ssh  root@${master_soc_ip} "rm -rf /opt/vrte"


    echo "--scp --"
    sshpass -p root scp -r ${W3_VRTE_PATH}/build/WAVE3.3_P-${type}-standard/debug/_bin_qnx_aarch64/out/opt/* root@${master_soc_ip}:/opt/



    echo "--chmod --"
    sshpass -p root ssh  root@${master_soc_ip} "chmod -R a+x /opt/app"
    sshpass -p root ssh  root@${master_soc_ip} "chmod -R a+x /opt/vrte"
} &

{
    ./do_build.sh -v  WAVE3.3_S -b ${type} || exit 1

    echo "--delete --"
    sshpass -p root ssh  root@${slave_soc_ip} "rm -rf /opt/app"
    sshpass -p root ssh  root@${slave_soc_ip} "rm -rf /opt/vrte"


    echo "--scp --"
    sshpass -p root scp -r ${W3_VRTE_PATH}/build/WAVE3.3_S-${type}-standard/debug/_bin_qnx_aarch64/out/opt/* root@${slave_soc_ip}:/opt/
    echo "--chmod --"

    sshpass -p root ssh  root@${slave_soc_ip} "chmod -R a+x /opt/app"
    sshpass -p root ssh  root@${slave_soc_ip} "chmod -R a+x /opt/vrte"
}
popd > /dev/null
}


###############################################################################
# Main
###############################################################################
PARAM_MODE=$1

if [ $# = "0" ] ; then

  build_all_project || exit 1
  RETURN_CODE=$?
else
  printf "Not a valid run option: \n"
fi
if [ "$RETURN_CODE" -eq "2" ]; then
    echo "delpoy aarch64 faild"
fi