message(STATUS "Building the STM daemon mock library")

add_library(STM_MOCK_APP_SHARED SHARED
    STM_AppSource.cpp
)

target_include_directories(STM_MOCK_APP_SHARED BEFORE PRIVATE
    ${EM_APPL}/deliverables/inc/${AR_VERSION}/ara/exec
    ${EM_APPL}/deliverables/src/ara_exec_state_client/inc
    ${EM_APPL}/deliverables/inc/${AR_VERSION}
    ./include
)

target_link_libraries(STM_MOCK_APP_SHARED
    EXM::THCLT
    EXM::ARA_EXEC_STATE_CLIENT_SHARED
    ${log-framework-if_LIBRARIES}
)

if(NOT ${TARGET} STREQUAL "QNX")
    target_link_libraries(STM_MOCK_APP_SHARED rt pthread)
endif()

install(TARGETS STM_MOCK_APP_SHARED DESTINATION lib COMPONENT VRTE_BT PERMISSIONS OWNER_READ OWNER_WRITE OWNER_EXECUTE)