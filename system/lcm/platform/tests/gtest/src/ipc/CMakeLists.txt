set(IPC_LIBRARY ipc)

set(SOURCE_CODE_PATH_PREFIX ${STM_CORE_DIR}/ipc)

add_library(${IPC_LIBRARY} STATIC
    ${SOURCE_CODE_PATH_PREFIX}/src/inc/msg_handler/MsgHandlerBase.cpp
    ${SOURCE_CODE_PATH_PREFIX}/src/inc/msg_protocol/rawdata/RawDataProtocol.cpp
    ${SOURCE_CODE_PATH_PREFIX}/src/inc/msg_router/MessageRouter.cpp
    MsgHandlerDummy.cpp)

target_include_directories(${IPC_LIBRARY} PUBLIC
    ${SOURCE_CODE_PATH_PREFIX}/include
    ${SOURCE_CODE_PATH_PREFIX}/include/inc/messages
    ${COMMON_DIR}
    ${PY_ENUM_GEN_DIR}
    ${STM_GEN_DIR}/com/bosch/wave3)

target_link_libraries(${IPC_LIBRARY} PUBLIC
    STM::LOG
    STM::MSG_LOOP)

add_library(STM::IPC ALIAS ${IPC_LIBRARY})

############ ut library ###############

set(IPC_UT_LIBRARY ipc_ut)
add_library(${IPC_UT_LIBRARY}
    IPCMessageTest.cpp)

target_link_libraries(${IPC_UT_LIBRARY} PUBLIC
    STM::IPC)

add_library(STM::IPC_UT ALIAS ${IPC_UT_LIBRARY})
