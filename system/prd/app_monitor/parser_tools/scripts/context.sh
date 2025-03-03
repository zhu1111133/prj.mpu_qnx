customer_array=("byd" "chery" "zeekr" "w3")
project_array=("dx" "idc" "dhu")
slm_components_array=("component" "component" "component")
slm_system_config_array=("system/byd/dx" "system" "system/rbxc")

MKDIR="mkdir -p"

SCRIPT_PATH=$(dirname $(readlink -f $0))

PRD_FLATCFG_FBS_DIR=$(readlink -f ${SCRIPT_PATH}/../../flatbuffers_parser/src/)

CUSTOMER=$1
PROJECT=""

function containsElement()
{
    local e match="$1"
    shift
    i=0 
    for e; do
        [[ "$e" == "$match" ]] && return $i
        i=$((i+1))
    done
    return -1
}

CUSTOMER=$1
containsElement "$CUSTOMER" "${customer_array[@]}"
ARRAY_INDEX=$?
if [ "$ARRAY_INDEX" -eq 255 ]; then
    echo -e "platforms: byd / chery / zeekr / w3"
    echo "[$1] is not contained"
    exit
fi

BUILD_DIR=$(readlink -f ${SCRIPT_PATH}/../build)
echo "BUILD_DIR: $BUILD_DIR"
$MKDIR $BUILD_DIR

# default value
INPUT_SLM_XML_DIR=$BUILD_DIR/slm_xml_input/
OUTPUT_SLM2PRD_DIR=$BUILD_DIR/slm2prd_output/

PRD_JSON_DIR=$BUILD_DIR/prd_json
PRD_JSON_NORMAL_PATH=${PRD_JSON_DIR}/normal/
PRD_JSON_RECOVERY_PATH=${PRD_JSON_DIR}/recovery/

# default OFF
USE_MONITOR_ONLY=OFF
if [ "$CUSTOMER" == "zeekr" ];then
    USE_MONITOR_ONLY=ON
fi

if [ "$CUSTOMER" == "w3" ];then
    PRD_DIR=$(readlink -f ${SCRIPT_PATH}/../../../)
    VRTE_DIR=$(readlink -f ${PRD_DIR}/../vrte)

    # flat header includes and flatc
    HOST_FLATBUFFERS_DIR="${VRTE_DIR}/prebuild/qnx_aarch64/vrte/sdk/opt/vrte/include/"
    OEM_CONFIGURATION_PRD_DIR="${PRD_DIR}/prd_config"
    export PATH=${VRTE_DIR}/prebuild/qnx_aarch64/vrte/sdk/opt/vrte/bin/:$PATH
    HOST_TOOL_BIN_DIR=${VRTE_DIR}/prebuild/qnx_aarch64/vrte/sdk/opt/vrte/bin
else
    QNX_ROOT_DIR=$(readlink -f ${SCRIPT_PATH}/../../../../../)
    echo "QNX_ROOT_DIR: $QNX_ROOT_DIR"

    VENDOR_ROOT_DIR=${QNX_ROOT_DIR}/vendor
    echo "VENDOR_ROOT_DIR: $VENDOR_ROOT_DIR"

    PROJECT=${project_array[$ARRAY_INDEX]}


    SLM_COMPONENTS_PATH=${slm_components_array[$ARRAY_INDEX]}
    SLM_SYSTEM_CONFIG_PATH=${slm_system_config_array[$ARRAY_INDEX]}

    # flat header includes and flatc
    HOST_FLATBUFFERS_DIR="${HOME}/project/debug_tool/prd_cfg/"
    OEM_CONFIGURATION_PRD_DIR="${VENDOR_ROOT_DIR}/$CUSTOMER/$PROJECT/3rdparty/oem_configuration/prd"
    SLM_ROOT_PATH="${VENDOR_ROOT_DIR}/$CUSTOMER/$PROJECT/slm/config"
    export PATH=${HOME}/project/debug_tool/prd_cfg:$PATH
    HOST_TOOL_BIN_DIR=${HOME}/project/debug_tool/prd_cfg
fi

PRD_XML_DIR=${OEM_CONFIGURATION_PRD_DIR}/config

PRD_FLATBUFFERS_PATH=${BUILD_DIR}/prd_flatbuffers/
PRD_FB_NORMAL_PATH=${PRD_FLATBUFFERS_PATH}/normal/
PRD_FB_RECOVERY_PATH=${PRD_FLATBUFFERS_PATH}/recovery/  

$MKDIR ${PRD_FB_NORMAL_PATH}
$MKDIR ${PRD_FB_RECOVERY_PATH}

FLATC=flatc

function execute()
{
    exe="$1"
    shift
    args="$@"
    # echo "execute $exe $args"

    if [ -f "$exe" ]; then
        ${exe} $args
    else 
        echo "$exe is not exist"
    fi
}
