set(DAEMON_DIR ${CMAKE_SOURCE_DIR}/source/crypto_daemon/svc)
set(MOCKS_DIR ${CMAKE_CURRENT_SOURCE_DIR}/mocks)
set(STUBS_DIR ${CMAKE_CURRENT_SOURCE_DIR}/stubs)
set(UTILITIES_DIR ${CMAKE_CURRENT_SOURCE_DIR}/utilities)
set(SECCFG_STUBS_DIR ${CMAKE_CURRENT_SOURCE_DIR}/config/seccfg/stubs)

function(compile_daemon_object NAME SOURCES)
  compile_object(${NAME} "${SOURCES}" ${DAEMON_DIR})
endfunction()

file(GLOB_RECURSE DAEMON_UTIL_SOURCES ${DAEMON_DIR}/util/*.cpp)
compile_daemon_object(daemon_util "${DAEMON_UTIL_SOURCES}")


file(GLOB_RECURSE DAEMON_DATASTORE_SOURCES ${DAEMON_DIR}/datastore/*.cpp)
compile_daemon_object(daemon_datastore "${DAEMON_DATASTORE_SOURCES}")

compile_object(
  daemon_ksp_mock
  ${CMAKE_CURRENT_SOURCE_DIR}/mocks/MockKeyStorageProvider.cpp
  "${DAEMON_DIR};${MOCKS_DIR}"
  )

add_subdirectory(providers)
add_subdirectory(handlers)
add_subdirectory(datastore)
add_subdirectory(ksp)
add_subdirectory(certificates)
add_subdirectory(config)
add_subdirectory(util)
add_subdirectory(exe)
