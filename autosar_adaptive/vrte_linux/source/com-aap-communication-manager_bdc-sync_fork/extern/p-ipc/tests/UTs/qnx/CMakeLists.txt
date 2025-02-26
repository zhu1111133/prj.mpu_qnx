# Add test executable & ctest
pipc_add_test_single(
    SUFFIX "UT"
    SOURCES
        QnxMp_UT.cpp
        Semaphores_Qnx_UT.cpp
)

# TODO: Don't know why this needs to be commented out, but hey, it works!
# target_link_libraries(${CURRENT_TEST_NAME} pipc_qnx)
