add_library(someip_mock_client INTERFACE)

target_include_directories(someip_mock_client INTERFACE
    ${COM-SOMEIP_INCLUDE_DIRS}
    ${MOCK_COMMON_INCLUDE}
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}>
)

target_link_libraries(someip_mock_client INTERFACE
    pipc
)
