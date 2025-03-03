# file(RELATIVE_PATH UT_NAME ${CMAKE_SOURCE_DIR}../diag/MDiag/gtest ${CMAKE_CURRENT_SOURCE_DIR})
set(UT_HANDLERS_NAME DiagEthernetHandlers)
set(UT_NAME ${UT_HANDLERS_NAME}_UT)
make_ut(NAME ${UT_NAME}
    SRC
    ${UT_NAME}.cpp
    ${SRC_PATH}/Components/rbDiag/diagHandlers/${UT_HANDLERS_NAME}.cpp
    ${SRC_PATH}/../Common/src/DiagUtilities.cpp
    ${MOCK_PATH}/ara/log/logger.cpp
    ${MOCK_PATH}/Common/src/DiagLog.cpp
    ${MOCK_PATH}/ara/core/abort.cpp
    ${MOCK_PATH}/Components/Dispatcher/src/Dispatcher.cpp
    INCLUDES
    # mock directory
    ${MOCK_PATH}
    ${MOCK_PATH}/Common/inc
    ${MOCK_PATH}/Components/Dispatcher/MsgHandler
    ${MOCK_PATH}/Components/Dispatcher/inc
    ${MOCK_PATH}/rbCommon
    # src directory to be tested
    ${SRC_PATH}/Components/rbDiag/diagHandlers
    )

if(LOCAL_DIAG_UT)
    run_ut(VERBOSE DEBUG
        TARGET
        ${UT_NAME}
        OUTDIR
        ${CMAKE_SOURCE_DIR}/UT/report
        )
endif()