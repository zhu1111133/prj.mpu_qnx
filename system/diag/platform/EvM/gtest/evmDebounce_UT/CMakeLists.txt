# file(RELATIVE_PATH UT_NAME ${CMAKE_SOURCE_DIR}../diag/MDiag/gtest ${CMAKE_CURRENT_SOURCE_DIR})
set(UT_NAME evmDebounce_UT)
make_ut(NAME ${UT_NAME}
    SRC
    ${UT_NAME}.cpp
    ${SRC_PATH}/Components/evmDebounce/src/EventStatus.cpp
    ${SRC_PATH}/Components/evmDebounce/src/EventCountStatus.cpp
    ${SRC_PATH}/Components/evmDebounce/src/EventTimerStatus.cpp
    ${SRC_PATH}/Components/evmDebounce/src/evmDebounce.cpp
    ${SRC_PATH}/Components/evmDebounce/src/TimerTaskThread.cpp
    ${SRC_PATH}/../Common/src/DiagUtilities.cpp
    ${MOCK_PATH}/ara/log/logger.cpp
    ${MOCK_PATH}/Common/src/DiagLog.cpp
    INCLUDES
    # mock directory
    ${MOCK_PATH}
    ${MOCK_PATH}/Common/inc
    ${MOCK_PATH}/rbEvM/
    # src directory to be tested
    ${SRC_PATH}/Components/evmDebounce/inc
    )

if(LOCAL_DIAG_UT)
    run_ut(VERBOSE DEBUG
        TARGET
        ${UT_NAME}
        OUTDIR
        ${CMAKE_SOURCE_DIR}/UT/report
        )
endif()