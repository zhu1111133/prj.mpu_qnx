# Add test executable & ctest
pipc_add_test_single(
    SUFFIX "BM"
    SOURCES
        queue_pipc_BM.cpp
)

if(PIPC_ENABLE_IOX_BENCHMARKS)
    target_sources(${CURRENT_TEST_NAME} PRIVATE
    queue_iox_BM.cpp)
    target_link_libraries(${CURRENT_TEST_NAME}
        iceoryx_utils)
endif()