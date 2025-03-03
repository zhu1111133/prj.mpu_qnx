# Add test executable & ctest
pipc_add_test_single(
    SUFFIX "UT"
    SOURCES 
        Queue_UT.cpp
        QueueMultithreading_UT.cpp
        SeqAndCnt_UT.cpp
        Socket_UT.cpp
)

target_link_libraries(${CURRENT_TEST_NAME} PRIVATE pipc_pimp pipc_logger)
