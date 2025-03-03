SCRIPT_PATH=$(dirname $(readlink -f $0))

source ${SCRIPT_PATH}/context.sh
source ${SCRIPT_PATH}/run_cmake.sh

# shift the platform argument consumed by context.sh
shift
if [ $# -ne 2 ];then
    echo "Format: $0 <NORMAL/RECOVERY> <component_name_in_prd_xml>"
    exit
fi
# echo "args: $1 $2"
launch_mode=$1
prd_xml_component_name=$2

# read prd xml files from 3rd-party repo OEM_CONFIGURATION_PRD_DIR
# gdb --args
$BUILD_DIR/bin/print_prd_node \
    --prd-xml-root-dir ${OEM_CONFIGURATION_PRD_DIR}/config \
    --launch-mode ${launch_mode} \
    --prd-xml-component-name ${prd_xml_component_name}
result=$?
if [ $result -ne 0 ];then
    echo "print_prd_node failed, check why."
    exit -1
fi
