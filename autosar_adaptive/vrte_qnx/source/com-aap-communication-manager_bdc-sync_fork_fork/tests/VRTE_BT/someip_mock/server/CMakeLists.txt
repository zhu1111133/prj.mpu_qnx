add_library(someip_mock_server SHARED
    RuntimeManager.cpp)

target_include_directories(someip_mock_server PRIVATE
    ${COM-SOMEIP_INCLUDE_DIRS}
    ${MOCK_COMMON_INCLUDE}
)

target_link_libraries(someip_mock_server PRIVATE
    pipc
)

add_dependencies(${CURRENT_TEST_TYPE}s someip_mock_server)

# install under share/tests, because it will not be packaged
install(
    TARGETS someip_mock_server
    DESTINATION "share/tests/lib"
    COMPONENT COM_TEST_BT
    PERMISSIONS OWNER_READ OWNER_WRITE OWNER_EXECUTE
    EXCLUDE_FROM_ALL)
