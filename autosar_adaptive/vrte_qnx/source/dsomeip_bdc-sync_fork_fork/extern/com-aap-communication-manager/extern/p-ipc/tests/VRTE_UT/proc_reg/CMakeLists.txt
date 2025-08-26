# Add test executable & ctest
pipc_add_test_single(
    SUFFIX "UT"
    SOURCES
        ${PIPC_SYSTEM_NAME}/Client_UT.cpp
        ${PIPC_SYSTEM_NAME}/Server_UT.cpp
)

# Linux uses GNU extensions, we can't be pedantic
if (${PIPC_SYSTEM_NAME} STREQUAL "linux")
  target_compile_options(proc_reg_UT PRIVATE "-Wno-pedantic")
endif()

# Enable access to private includes
target_link_include_directories(proc_reg_UT pipc_proc_reg)
target_link_libraries(proc_reg_UT PRIVATE pipc_logger)