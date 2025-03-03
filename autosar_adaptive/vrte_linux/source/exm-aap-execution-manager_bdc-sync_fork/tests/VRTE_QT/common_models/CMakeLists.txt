
message(STATUS "Building the STM daemon mock library")

add_library(STM_MOCK_APP_SHARED SHARED
    ${CMAKE_CURRENT_SOURCE_DIR}/apis/STM_AppSource.cpp
)

target_include_directories(
    STM_MOCK_APP_SHARED
    PUBLIC ./apis/include
    PRIVATE ${EM_APPL}/deliverables/inc/${AR_VERSION}
)

target_link_libraries(STM_MOCK_APP_SHARED
    EXM::ARA_EXEC_STATE_CLIENT
    ${log-framework-if_LIBRARIES}
)

if(NOT ${TARGET} STREQUAL "QNX")
    target_link_libraries(STM_MOCK_APP_SHARED rt pthread)
endif()

install(TARGETS STM_MOCK_APP_SHARED DESTINATION lib COMPONENT VRTE_QT PERMISSIONS OWNER_READ OWNER_WRITE OWNER_EXECUTE)
