# Add test executable & ctest
pipc_add_test_single(
    SUFFIX "UT" 
    SOURCES
        mock_Socket_UT.cpp
        mock_MappedPtr_UT.cpp
)

add_executable(
    Real_User
        main.cpp
)

target_link_libraries(${CURRENT_TEST_NAME} PRIVATE 
    pipc_pimp 
    pipc_shmem
    pipc_logger)
target_link_libraries(Real_User 
    pipc_pimp
    pipc_shmem
    pipc_logger)
