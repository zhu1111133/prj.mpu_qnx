#! /bin/bash
SCRIPT_PATH=$(dirname $(readlink -f $0))

BIN_DIR=${SCRIPT_PATH}/bin
PRD_DIR=$(readlink -f ${SCRIPT_PATH}/../)
# echo "PRD_DIR = ${PRD_DIR}"

VRTE_DIR=$(readlink -f ${PRD_DIR}/../../autosar_adaptive/vrte_linux)

PRD_FLATCFG_FBS_DIR=${PRD_DIR}/app_monitor/flatbuffers_parser/src

# echo "VRTE_DIR = ${VRTE_DIR}"
export PATH=${VRTE_DIR}/prebuilds/aarch64/sdk/bin/:$PATH

# echo "path = ${PATH}"
FLATC=flatc

PRD_XML_DIR=$SCRIPT_PATH/config

PRD_JSON_DIR=$SCRIPT_PATH/prd_json/linux
PRD_JSON_NORMAL_PATH=$PRD_JSON_DIR/normal

# param[in]: indicate that where is the prd.xml
# param[out]: indicate that where to generate the json format files
$BIN_DIR/xml2json --xml-path=$PRD_XML_DIR --json-dir=$PRD_JSON_DIR
result=$?
if [ $result -ne 0 ];then
    echo "xml2json failed, check why."
    exit -1
fi

PRD_FLATBUFFERS_PATH=$SCRIPT_PATH/prd_flatbuffers
PRD_FB_NORMAL_PATH=${PRD_FLATBUFFERS_PATH}/normal/linux

for file in `ls ${PRD_JSON_NORMAL_PATH}`;do
    ${FLATC} -o ${PRD_FB_NORMAL_PATH} --binary ${PRD_FLATCFG_FBS_DIR}/prd_flatcfg.fbs ${PRD_JSON_NORMAL_PATH}/$file
done
echo "tranlsate from json to flatbuffers.. done"

# brief: used to check whether the information in xml is exactly the same as in flatbuffers
# param[in]: indicate that where is the prd.xml
# param[in]: indicate that where are the flatbuffers binaries
$BIN_DIR/check_sanity_for_flat --xml-path=$PRD_XML_DIR --flatbuffers-dir=$PRD_FLATBUFFERS_PATH
