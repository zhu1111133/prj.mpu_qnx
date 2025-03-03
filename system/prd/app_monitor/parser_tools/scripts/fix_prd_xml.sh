SCRIPT_PATH=$(dirname $(readlink -f $0))

source ${SCRIPT_PATH}/context.sh
INPUT_SLM_XML_DIR=${SLM_ROOT_PATH}
source ${SCRIPT_PATH}/run_cmake.sh

# shift the platform argument consumed by context.sh
shift
if [ $# -ne 3 ];then
    echo "Format: $0 <NORMAL/RECOVERY> <prd_xml_filename> <component_name_in_prd_xml>"
    exit
fi
# echo "args: $1 $2 $3"
launch_mode=$1
prd_xml_filename=$2
prd_xml_component_name=$3

# read slm xml files from slm/config/
# read prd xml files from 3rd-party repo OEM_CONFIGURATION_PRD_DIR
# update prd xml files to 3rd-party repo OEM_CONFIGURATION_PRD_DIR
# gdb --args
$BUILD_DIR/bin/fix_prd_xml \
    --prd-xml-root-dir ${OEM_CONFIGURATION_PRD_DIR}/config \
    --slm-xml-root-dir ${SLM_ROOT_PATH} \
    --slm-system-config-path ${SLM_SYSTEM_CONFIG_PATH} \
    --slm-component-path ${SLM_COMPONENTS_PATH} \
    --launch-mode ${launch_mode} \
    --prd-xml-filename ${prd_xml_filename} \
    --prd-xml-component-name ${prd_xml_component_name}
result=$?
if [ $result -ne 0 ];then
    echo "fix_prd_xml failed, check why."
    exit -1
fi
