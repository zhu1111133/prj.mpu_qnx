set(DAEMON_DIR ${CMAKE_SOURCE_DIR}/source/crypto_daemon/svc)
set(DAEMON_UT_MOCKS_DIR ${CMAKE_SOURCE_DIR}/tests/VRTE_UT/daemon/mocks)

add_subdirectory(cryp)
add_subdirectory(keys)
add_subdirectory(x509)
