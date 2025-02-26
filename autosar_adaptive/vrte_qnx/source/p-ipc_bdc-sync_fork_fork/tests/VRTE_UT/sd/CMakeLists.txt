# Add test executable & ctest
pipc_add_test_single(
    SUFFIX "UT"
    SOURCES
        AppContainer_UT.cpp
        App_UT.cpp
        GlobalErrorHandler.cpp
        ListenerThread_UT.cpp
        ProcConnectionListener_UT.cpp
        Runtime_UT.cpp
        SdRegistries_UT.cpp
        SdThreadPool_UT.cpp
)

# Enable access to private includes
target_link_include_directories(${CURRENT_TEST_NAME} pipc_sd)

target_link_libraries(${CURRENT_TEST_NAME} PRIVATE pipc_transport pipc_logger)
