# Add test executable & ctest
pipc_add_test_single(
    SUFFIX "UT"
    SOURCES 
        Listener_UT.cpp
        Socket_UT.cpp
        TISocket_UT.cpp
)
