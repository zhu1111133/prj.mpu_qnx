#! /bin/bash
SCRIPT_PATH=$(dirname $(readlink -f $0))
PRD_DIR=$(readlink -f ${SCRIPT_PATH}/../../../)
VRTE_DIR=$(readlink -f ${PRD_DIR}/../vrte)

PRD_FLATCFG_FBS_DIR=${PRD_DIR}/app_monitor/flatbuffers_parser/src
export PATH=${VRTE_DIR}/prebuild/qnx_aarch64/vrte/sdk/opt/vrte/bin/:$PATH
FLATC=flatc

for file in $(ls *.json); do
    ${FLATC} -o ./ --binary ${PRD_FLATCFG_FBS_DIR}/prd_flatcfg.fbs $file
done
echo "tranlsate from json to flatbuffers.. done"

