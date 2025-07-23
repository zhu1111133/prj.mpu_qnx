# Add test executable & ctest
pipc_add_test_single(
    SUFFIX "UT"
    SOURCES 
        DeferredWriter_UT.cpp
        MpMcQueue_UT.cpp
        MpMcQueueHeap_UT.cpp
        MpScQueue_UT.cpp
        SpScOvQueue_UT.cpp
        SpScQueue_UT.cpp
)

target_link_libraries(${CURRENT_TEST_NAME} PRIVATE pipc_queue)
