cmake_minimum_required(VERSION 3.13)

set(APP_NAME "crypto_qtapp")

message(STATUS "Configure ${APP_NAME} in ${CMAKE_BUILD_TYPE}")

file(GLOB_RECURSE QT_SOURCES ${CMAKE_CURRENT_SOURCE_DIR}/*.cpp)
add_executable(${APP_NAME}
    ${QT_SOURCES}
)

add_dependencies(qt ${APP_NAME})

target_compile_options(${APP_NAME} PRIVATE "-Werror")

target_include_directories(
    ${APP_NAME}
    PRIVATE
    ${CMAKE_SOURCE_DIR}
    ${CMAKE_SOURCE_DIR}/source/crypto_api/inc/ara/crypto/common/
    ${CMAKE_SOURCE_DIR}/source/crypto_api/inc/util/
)
target_link_libraries(${APP_NAME} crypto_api GTest::gtest_main gen_cp_mapping_for_qt)

# generate input files for key import
execute_process(
  COMMAND
  ${CMAKE_SOURCE_DIR}/tools/bin/importfmt
  batch
  ${CMAKE_CURRENT_SOURCE_DIR}/import_data/
  ${CMAKE_CURRENT_BINARY_DIR}/import_data/

  RESULTS_VARIABLE IMPORTFMT_RESULT
  )

if (IMPORTFMT_RESULT EQUAL "0")
  message(STATUS "Inputs for key import generated succesfully")
else()
  message(FATAL_ERROR "Failed to generate inputs for key import: ${IMPORTFMT_RESULT}")
endif()

install(TARGETS ${APP_NAME}  DESTINATION share/test/bin/)
install(
  DIRECTORY ${CMAKE_CURRENT_BINARY_DIR}/import_data/
  DESTINATION share/test/bin/import_data/
)

install(
  DIRECTORY PersistentKeysRbQT
  DESTINATION share/test/bin
)

set(DAEMON_EXE ${CMAKE_BINARY_DIR}/source/crypto_daemon/exe/crypto_daemon)
set(QT_EXE ${CMAKE_CURRENT_BINARY_DIR}/crypto_qtapp)
set(QT_LOG_BASE_DIR ${CMAKE_BINARY_DIR}/test_logs)
add_test(
  NAME crypto_qtapp_dn
  COMMAND ${CMAKE_SOURCE_DIR}/tools/dn-test-driver/test-driver.py start -d "${DAEMON_EXE} -k seccfg" -t "${QT_EXE} --gtest_filter=Cryp* --gtest_repeat=2" -l ${QT_LOG_BASE_DIR}/dn
)

if (STRIP_BINS)
  add_custom_command(TARGET ${APP_NAME} POST_BUILD COMMAND ${CMAKE_STRIP} --strip-all $<TARGET_FILE:${APP_NAME}>)
endif()
