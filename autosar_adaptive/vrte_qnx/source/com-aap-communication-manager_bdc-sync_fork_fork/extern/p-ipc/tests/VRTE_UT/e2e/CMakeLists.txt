# Add test executable & ctest
pipc_add_test_single(
    SUFFIX "UT"
    SOURCES 
        IntegralInverseProtected_UT.cpp
        IntegralUnprotected_UT.cpp
        TypeInverseProtected_UT.cpp
        TypeUnprotected_UT.cpp
)

target_link_libraries(${CURRENT_TEST_NAME} PRIVATE pipc_e2e)
