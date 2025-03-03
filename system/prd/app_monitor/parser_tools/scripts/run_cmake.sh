cd $BUILD_DIR
cmake -S ../ -B ./  \
    -D OEM_CONFIGURATION_PRD_DIR=${OEM_CONFIGURATION_PRD_DIR} \
    -D USE_MONITOR_ONLY=${USE_MONITOR_ONLY} \
    -D HOST_FLATBUFFERS_DIR=${HOST_FLATBUFFERS_DIR} \
    -D HOST_TOOL_BIN_DIR=${HOST_TOOL_BIN_DIR} \
    -D INPUT_SLM_XML_DIR=${INPUT_SLM_XML_DIR} \
    -D OUTPUT_SLM2PRD_DIR=${OUTPUT_SLM2PRD_DIR} \
    -D PRD_JSON_DIR=${PRD_JSON_DIR}

# cmake --build . -j88
cmake --build . --target install -j88
if [ $? -ne 0 ]; then
    exit -1
fi
