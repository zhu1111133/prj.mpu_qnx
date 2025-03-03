set(IPC_LIBRARY ipc)

add_library(${IPC_LIBRARY} STATIC
    src/inc/msg_handler/MsgHandlerBase.cpp
    src/inc/msg_handler/MsgHandlerEINC.cpp
    #src/inc/msg_handler/MsgHandlerTester.cpp
    src/inc/msg_protocol/rawdata/RawDataProtocol.cpp
    src/inc/msg_router/MessageRouter.cpp
    )

target_link_libraries(${IPC_LIBRARY} PUBLIC com-communication-manager)

target_include_directories(${IPC_LIBRARY} PUBLIC
    include
    include/inc/messages/
    ${COMMON_DIR}
    ${PY_ENUM_GEN_DIR}
    ${STM_GEN_DIR}/com/bosch/wave3)

target_link_libraries(${IPC_LIBRARY} PUBLIC
    STM::LOG
    svi_einc_handler_proxy_lib
    STM::FDBUS
    STM::MSG_LOOP
    STM::OS_INFRASTRUCTURE)

add_library(STM::IPC ALIAS ${IPC_LIBRARY})
