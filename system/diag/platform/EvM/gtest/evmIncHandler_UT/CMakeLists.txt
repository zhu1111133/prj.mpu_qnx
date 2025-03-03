# file(RELATIVE_PATH UT_NAME ${CMAKE_SOURCE_DIR}../diag/MDiag/gtest ${CMAKE_CURRENT_SOURCE_DIR})
set(UT_NAME evmIncHandler_UT)
make_ut(NAME ${UT_NAME}
    SRC
    ${UT_NAME}.cpp
    ${SRC_PATH}/Components/evmDispacther/MsgHandler/evmIncHandler.cpp
    ${SRC_PATH}/../Common/src/DiagUtilities.cpp
    ${MOCK_PATH}/ara/log/logger.cpp
    ${MOCK_PATH}/Common/src/DiagLog.cpp
    ${MOCK_PATH}/Components/evmDispacther/src/evmDispacther.cpp
    ${MOCK_PATH}/ara/core/abort.cpp
    ${MOCK_PATH}/com/bosch/wave3/einc/eincinterface_proxy.cpp
    # ${MOCK_PATH}/Components/evmDispacther/MsgHandler/evmFsiHandler.cpp
    INCLUDES
    # mock directory
    ${MOCK_PATH}
    ${MOCK_PATH}/einc/common/inc
    ${MOCK_PATH}/Common/inc
    ${MOCK_PATH}/Components/evmDispacther/inc
    ${MOCK_PATH}/sys/
    # src directory to be tested
    ${SRC_PATH}/Components/evmDispacther/MsgHandler
    )

if(LOCAL_DIAG_UT)
run_ut(VERBOSE DEBUG
    TARGET
    ${UT_NAME}
    OUTDIR
    ${CMAKE_SOURCE_DIR}/UT/report
    )
endif()