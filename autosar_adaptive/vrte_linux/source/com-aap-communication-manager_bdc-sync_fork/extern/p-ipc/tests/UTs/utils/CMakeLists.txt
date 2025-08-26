
# Add test executable & ctest
pipc_add_test_single(
    SUFFIX "UT"
    ENABLE_CAP_SETUID
    SOURCES 
        Command_UT.cpp
        DeferredWriter_UT.cpp
        ErrorHandler_UT.cpp
        FastSemaphore_UT.cpp
        Logger_UT.cpp
        Optional_UT.cpp
        Permission_UT.cpp
        Registry_UT.cpp
        Semaphore_UT.cpp
        TimeSpec_UT.cpp
        Tuple_UT.cpp
        TrivialOptional_UT.cpp
        TrivialVariant_UT.cpp
)
