SCRIPT_PATH=$(dirname $(readlink -f $0))
source ${SCRIPT_PATH}/common.sh

echo "INPUT_SLM_XML_DIR:$INPUT_SLM_XML_DIR"
echo "OUTPUT_SLM2PRD_DIR:$OUTPUT_SLM2PRD_DIR"

# 1. copy slm xml files from slm repo
$MKDIR $INPUT_SLM_XML_DIR
rm -f $INPUT_SLM_XML_DIR/*.xml
SLM_REPO_DIR="${VENDOR_ROOT_DIR}/$CUSTOMER/$PROJECT/slm/config"
echo "SLM_REPO_DIR: $SLM_REPO_DIR"

if [ -d "$SLM_REPO_DIR/$SLM_COMPONENTS_PATH" ]; then
    cp $SLM_REPO_DIR/$SLM_COMPONENTS_PATH/* $INPUT_SLM_XML_DIR
    if [ -f "$SLM_REPO_DIR/$SLM_SYSTEM_CONFIG_PATH/slm.xml" ]; then
        cp $SLM_REPO_DIR/$SLM_SYSTEM_CONFIG_PATH/slm.xml $SLM_REPO_DIR/$SLM_SYSTEM_CONFIG_PATH/slm_recovery.xml $INPUT_SLM_XML_DIR
    fi
else
    echo "$SLM_REPO_DIR/$SLM_COMPONENTS_PATH/ is NOT exist, pls check.."
    exit
fi

# maybe oem slm config exist
SLM_OEM_REPO_DIR="${QNX_ROOT_DIR}/qcom_qnx/oem/startup/slm"
if [ -d "$SLM_OEM_REPO_DIR" ]; then
    cp $SLM_OEM_REPO_DIR/* $INPUT_OEM_DIR
fi

valid=`ls $INPUT_SLM_XML_DIR | grep ^SLM_.*.xml | wc -l`
valid2=`ls $INPUT_SLM_XML_DIR/slm.xml $INPUT_SLM_XML_DIR/slm_recovery.xml 2>/dev/null`
if ! [ -n "$valid" -a -n "$valid2" ]; then
    echo "lack of SLM_XX.xml/slm.xml, pls check the contents of $INPUT_SLM_XML_DIR/"
    help $0
    exit
fi
num=`ls $INPUT_SLM_XML_DIR/ |wc -l`
if [ $num -eq 0 ]; then
    echo "reset the input directory as no xml files are found"
    exit
fi

# 2. remove 'SLM:' from tag name in every xml file
sed -i 's/SLM://g' $INPUT_SLM_XML_DIR/*.xml
# sed -i 's/SLM://g' $INPUT_OEM_DIR/*.xml

# 3. remove files in $OUTPUT_SLM2PRD_DIR
rm -f $OUTPUT_SLM2PRD_DIR/*.xml
# rm -f $OUTPUT_OEM_DIR/*.xml
$MKDIR $OUTPUT_SLM2PRD_DIR
# $MKDIR $OUTPUT_OEM_DIR

# 4. run test_xml_parser to generate xml files we need
echo running...

execute ./bin/slm2prd

num=`ls $OUTPUT_SLM2PRD_DIR/ |wc -l`
if [ $num -eq 0 ]; then
    echo -e "\nrun failed as $OUTPUT_SLM2PRD_DIR/ is empty"
else
    # sm52IncDispatcher creates mq files based on `cwd` which is get from /bin/on
    # sed -i 's#/dev/mq/#/dev/mq/bin/#g' $OUTPUT_SLM2PRD_DIR/PRD_*.xml
    echo -e "\nrun OK"
fi