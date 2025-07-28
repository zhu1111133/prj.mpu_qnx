
# Add test executable & ctest
pipc_add_test_single(
    SUFFIX "UT"
    ENABLE_CAP_SETUID
    SOURCES 
        Command_UT.cpp
        ErrnoToReturnCode_UT.cpp
        ErrorHandler_UT.cpp
        FastSemaphore_UT.cpp
        FixedString_UT.cpp
        Optional_UT.cpp
        Permission_UT.cpp
        Registry_UT.cpp
        Semaphore_UT.cpp
        StringView_UT.cpp
        Tags_UT.cpp
        TimeSpec_UT.cpp
        TrivialVariant_UT.cpp
        Tuple_UT.cpp
        VariableSizeArray_UT.cpp
)

target_link_libraries(${CURRENT_TEST_NAME} PRIVATE pipc_utils pipc_logger)
