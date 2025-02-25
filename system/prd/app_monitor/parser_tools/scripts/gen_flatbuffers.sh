SCRIPT_PATH=$(dirname $(readlink -f $0))
source ${SCRIPT_PATH}/common.sh

# read prd xml files from 3rd-party repo OEM_CONFIGURATION_PRD_DIR
# generate json files to $BUILD_DIR/prd_json/
# generate flatbuffers binary files to $BUILD_DIR/prd_flatbuffers/
execute $BUILD_DIR/bin/xml2json --xml-path=${PRD_XML_DIR}  --json-dir=${PRD_JSON_DIR}
result=$?
if [ $result -ne 0 ];then
    echo "xml2json failed, check why."
    exit -1
fi 
for file in `ls ${PRD_JSON_NORMAL_PATH}`;do
    ${FLATC} -o ${PRD_FB_NORMAL_PATH} --binary ${PRD_FLATCFG_FBS_DIR}/prd_flatcfg.fbs ${PRD_JSON_NORMAL_PATH}/$file
done

for file in `ls ${PRD_JSON_RECOVERY_PATH}`;do
    ${FLATC} -o ${PRD_FB_RECOVERY_PATH} --binary ${PRD_FLATCFG_FBS_DIR}/prd_flatcfg.fbs ${PRD_JSON_RECOVERY_PATH}/$file
done

# collect data from xml files, collect data from flatbuffers files
# compare them for sanity
execute $BUILD_DIR/bin/check_sanity_for_flat --xml-path=${PRD_XML_DIR} --flatbuffers-dir=${PRD_FLATBUFFERS_PATH}
