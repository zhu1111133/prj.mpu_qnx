# Add test executable & ctest
pipc_add_test_single(
    SUFFIX "UT"
    ENABLE_CAP_SETUID
    SOURCES
        AccessControlList_UT.cpp
        Psx_UT.cpp
)

if(${PIPC_SYSTEM_NAME} STREQUAL "linux")
    target_sources(psx_UT PRIVATE
        PsxLinux_UT.cpp
    )
endif()
