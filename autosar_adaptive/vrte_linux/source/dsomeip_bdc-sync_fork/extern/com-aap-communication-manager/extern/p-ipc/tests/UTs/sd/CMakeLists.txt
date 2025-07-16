# Add test executable & ctest
pipc_add_test_single(
    SUFFIX "UT"
    SOURCES
        App_UT.cpp
        SdRegistries_UT.cpp
        Runtime_UT.cpp
)

# Enable access to private includes
target_link_include_directories(sd_UT pipc_sd)
