# Add test executable & ctest
pipc_add_ut(
    SOURCES
        File_UT.cpp
        MappedPtr_UT.cpp
        Mapping_UT.cpp
)

target_link_libraries(${CURRENT_TEST_NAME_LIB} PRIVATE pipc_shmem)
