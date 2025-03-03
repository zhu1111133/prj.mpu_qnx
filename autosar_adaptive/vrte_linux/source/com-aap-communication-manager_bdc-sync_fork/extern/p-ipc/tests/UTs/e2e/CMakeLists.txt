set(UTILS_OTHER_SOURCES)
# Qnx-specific sources
if (${CMAKE_SYSTEM_NAME} STREQUAL "QNX")
    set(UTILS_OTHER_SOURCES Semaphores_Qnx_UT.cpp)
endif()

# Add test executable & ctest
pipc_add_test_single(
    SUFFIX "UT"
    SOURCES 
        IntegralInverseProtected_UT.cpp
        IntegralUnprotected_UT.cpp
        TypeInverseProtected_UT.cpp
        TypeUnprotected_UT.cpp
)
