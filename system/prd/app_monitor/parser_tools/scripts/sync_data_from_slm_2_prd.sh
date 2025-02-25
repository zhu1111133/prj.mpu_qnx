SCRIPT_PATH=$(dirname $(readlink -f $0))
source ${SCRIPT_PATH}/context.sh
INPUT_SLM_XML_DIR=${SLM_ROOT_PATH}
source ${SCRIPT_PATH}/run_cmake.sh


# read slm xml files from slm/config/
# read prd xml files from 3rd-party repo OEM_CONFIGURATION_PRD_DIR
# update prd xml files to 3rd-party repo OEM_CONFIGURATION_PRD_DIR
# gdb --args
$BUILD_DIR/bin/sync_data_from_slm_2_prd \
    --prd-xml-root-dir ${OEM_CONFIGURATION_PRD_DIR}/config \
    --slm-xml-root-dir ${SLM_ROOT_PATH} \
    --slm-system-config-path ${SLM_SYSTEM_CONFIG_PATH} \
    --slm-component-path ${SLM_COMPONENTS_PATH}
result=$?
if [ $result -ne 0 ];then
    echo "sync_data_from_slm_2_prd failed, check why."
    exit -1
fi
