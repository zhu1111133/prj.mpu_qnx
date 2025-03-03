# parent target for all ut targets
add_custom_target(ut)

# parent target for all qt targets
add_custom_target(qt)

# parent target for all sct targets
add_custom_target(sct)

# Defines new UT with common things added(e.g. links with gtest, gmock; adds test to ctest etc.)
# Args:
#   One value:
#     TARGET: name of the target to create(i.e. name of binary)
#   Multi-value:
#     SOURCES: sorces files to compile
#     LIBS: libraries to link
#     INCLUDES: include directories to add
#     DEFINES: compile definitions to add
#     ENV_VARS: environment variables to add for ctest run
# Options:
#   NO_WARNING_AS_ERROR: don't treat warnings as errors, i.e. don't add -Werror
#   NO_REPEAT: don't repeat the test, i.e. don't add --gtest_repeat
#   NO_SANITIZERS: don't add sanitizer flags
#
# Example:
#   add_crypto_ut(
#     TARGET Example_UT
#     SOURCES Example_UT.cpp SomeFile.cpp
#     INCLUDES some_dir some_other_dir
#     LIBS some_lib some_other_lib
#     DEFINES some_define some_other_define
#     NO_WARNING_AS_ERROR
#   )
function(add_crypto_ut)
  set(options NO_WARNING_AS_ERROR NO_REPEAT NO_SANITIZERS WITH_OBJECT_ALLOCATOR)
  set(oneValueArgs TARGET)
  set(multiValueArgs SOURCES LIBS INCLUDES DEFINES ENV_VARS)
  cmake_parse_arguments(UT "${options}" "${oneValueArgs}" "${multiValueArgs}" ${ARGN})

  if(NOT DEFINED UT_TARGET)
    message(FATAL_ERROR "Missing TARGET arg")
  endif()
  if(NOT UT_SOURCES)
    message(FATAL_ERROR "Missing SOURCES arg for TARGET ${UT_TARGET}")
  endif()

  add_executable(${UT_TARGET} ${UT_SOURCES})
  target_include_directories(${UT_TARGET} PRIVATE ${UT_INCLUDES})
  target_link_libraries(${UT_TARGET}
    PRIVATE
    ${UT_LIBS}
    GTest::gtest_main
    GTest::gmock
    ${CORE_TYPES_LIBRARIES}
  )

  if(${CMAKE_SYSTEM_NAME} MATCHES "Linux")
    target_link_libraries(${UT_TARGET} PRIVATE acl)
  endif()

  target_compile_definitions(${UT_TARGET} PRIVATE __UT__ ${UT_DEFINES})

  target_compile_options(${UT_TARGET} PRIVATE -Wno-unused-parameter)

  if (NOT UT_NO_WARNING_AS_ERROR)
    target_compile_options(${UT_TARGET} PRIVATE -Werror)
  endif()

  if (USE_ASAN OR USE_TSAN)
    if (UT_NO_SANITIZERS)
      target_compile_options(${UT_TARGET} PRIVATE "-fno-sanitize=all")
    endif()
  endif()

  if (UT_WITH_OBJECT_ALLOCATOR)
    target_include_directories(${UT_TARGET} PUBLIC ${CMAKE_SOURCE_DIR}/source/crypto_ipc/src/uds_shm/)
    if(${CMAKE_SYSTEM_NAME} MATCHES "Linux")
      target_include_directories(${UT_TARGET} PUBLIC ${CMAKE_SOURCE_DIR}/source/crypto_ipc/src/uds_shm/linux/)
    else()
      target_include_directories(${UT_TARGET} PUBLIC ${CMAKE_SOURCE_DIR}/source/crypto_ipc/src/uds_shm/qnx/)
      target_compile_definitions(${UT_TARGET} PUBLIC QNX)
    endif()
  endif()

  if (UT_NO_REPEAT)
    add_test(NAME ${UT_TARGET} COMMAND ${UT_TARGET})
  else()
    add_test(NAME ${UT_TARGET} COMMAND ${UT_TARGET} --gtest_repeat=2)
  endif()

  set_property(TEST ${UT_TARGET} PROPERTY LABELS ut)

  if (UT_ENV_VARS)
    set_property(TEST ${UT_TARGET} PROPERTY ENVIRONMENT ${UT_ENV_VARS})
  endif()

  if (USE_VALGRIND)
    add_test(
      NAME ${UT_TARGET}_vg
      COMMAND ${VALGRIND_CMD} ${CMAKE_CURRENT_BINARY_DIR}/${UT_TARGET}
    )
    set_property(TEST ${UT_TARGET}_vg PROPERTY ENVIRONMENT ${UT_ENV_VARS})
  endif()

  if (ENABLE_GCOV_COVERAGE)
    append_coverage_compiler_flags_to_target(${UT_TARGET})
    setup_target_for_coverage_gcovr_html(
      NAME coverage-${UT_TARGET}
      EXECUTABLE ctest -R "^${UT_TARGET}$"
      EXCLUDE
      "${CMAKE_SOURCE_DIR}/tests/VRTE_UT/*"
      "${CMAKE_SOURCE_DIR}/_build/*"
    )
  endif()

  if (STRIP_BINS)
    add_custom_command(TARGET ${UT_TARGET} POST_BUILD COMMAND ${CMAKE_STRIP} --strip-all $<TARGET_FILE:${UT_TARGET}>)
  endif()

  add_dependencies(ut ${UT_TARGET})

  if(${DO_COVERAGE} MATCHES "True")
          coverage_instrument_targets(
          TARGETS ${UT_TARGET}
    )
  endif()
endfunction()

# Defines new QT with common things added(e.g. links with crypto_api, gtest etc.; adds test to ctest etc.)
# Args:
#   One value:
#     TARGET: name of the target to create(i.e. name of binary)
#     PROCESS_IDENTIFIER: name of the process, used for InstanceSpecifiers
#   Multi-value:
#     SOURCES: sources files to compile
#     LIBRARIES addional libraries to link to the target
# Options:
#   NO_CTEST: don't add the test to ctest execution
#
# Example:
#   add_crypto_qt(
#     TARGET Example_QT
#     SOURCES Example_QT.cpp
#     LIBRARIES example_lib
#   )
function(add_crypto_qt)
  set(options NO_CTEST NO_INSTALL)
  set(oneValueArgs TARGET DAEMON_ARGS TESTAPP_ARGS PROCESS_IDENTIFIER)
  set(multiValueArgs SOURCES LIBRARIES)
  cmake_parse_arguments(QT "${options}" "${oneValueArgs}" "${multiValueArgs}" ${ARGN})

  add_executable(${QT_TARGET} ${QT_SOURCES})

  if (NOT QT_PROCESS_IDENTIFIER)
    set(QT_PROCESS_IDENTIFIER "CryptoQTProcess")
  endif()

  target_include_directories(
    ${QT_TARGET}
    PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}
  )

  target_link_libraries(
    ${QT_TARGET}
    PRIVATE
    GTestMain
    crypto_api
    ${QT_LIBRARIES}
  )

  target_compile_options(${QT_TARGET} PRIVATE -Werror)

  if (NOT QT_NO_CTEST)
    set(DAEMON_EXE $<TARGET_FILE:crypto_daemon>)
    set(TESTAPP_EXE $<TARGET_FILE:${QT_TARGET}>)
    set(LOG_DIR ${CMAKE_BINARY_DIR}/test_logs/${QT_TARGET})

    add_test(
      NAME
      ${QT_TARGET}
      COMMAND
      ${CMAKE_SOURCE_DIR}/tools/dn-test-driver/test-driver.py start
      -d "${DAEMON_EXE} -k seccfg ${QT_DAEMON_ARGS}"
      -t "${TESTAPP_EXE} --gtest_repeat=2 ${QT_TESTAPP_ARGS}"
      -l ${LOG_DIR}
    )

    set_property(TEST ${QT_TARGET} PROPERTY ENVIRONMENT "PROCESSIDENTIFIER=${QT_PROCESS_IDENTIFIER}")
    set_property(TEST ${QT_TARGET} PROPERTY LABELS qt)
    set_property(TEST ${QT_TARGET} PROPERTY RUN_SERIAL TRUE)
  endif()

  if (STRIP_BINS)
    add_custom_command(TARGET ${QT_TARGET} POST_BUILD COMMAND ${CMAKE_STRIP} --strip-all $<TARGET_FILE:${QT_TARGET}>)
  endif()

  add_dependencies(qt ${QT_TARGET})

  if (NOT QT_NO_INSTALL)
    install(TARGETS ${QT_TARGET} DESTINATION share/test/bin/qt)
  endif()

endfunction()

# Defines new SCT with common things added(e.g. links with gtest etc.; adds test to ctest etc.)
# Args:
#   One value:
#     TARGET: name of the target to create(i.e. name of binary)
#   Multi-value:
#     SOURCES: sorces files to compile
#     LIBS: libraries to link
#     INCLUDES: include directories to add
#     DEFINES: compile definitions to add
# Options:
#   NO_CTEST: don't add the test to ctest execution
#   NO_PARALLEL: don't run the test in parallel
#
# Example:
#   add_crypto_sct(
#     TARGET Example_SCT
#     SOURCES Example_SCT.cpp
#   )
function(add_crypto_sct)
  set(options NO_CTEST NO_PARALLEL)
  set(oneValueArgs TARGET)
  set(multiValueArgs SOURCES LIBS INCLUDES DEFINES)
  cmake_parse_arguments(SCT "${options}" "${oneValueArgs}" "${multiValueArgs}" ${ARGN})

  if(NOT DEFINED SCT_TARGET)
    message(FATAL_ERROR "Missing TARGET arg")
  endif()
  if(NOT SCT_SOURCES)
    message(FATAL_ERROR "Missing SOURCES arg for TARGET ${SCT_TARGET}")
  endif()

  add_executable(${SCT_TARGET} ${SCT_SOURCES})
  target_link_libraries(
    ${SCT_TARGET}
    PRIVATE
    ${SCT_LIBS}
    GTestMain
    GTest::gmock
    ${core-types_LIBRARIES}
    ${log-framework-if_LIBRARIES}
  )

  target_include_directories(${SCT_TARGET} PRIVATE ${SCT_INCLUDES})

  target_compile_definitions(${SCT_TARGET} PRIVATE ${SCT_DEFINES})

  target_compile_options(${SCT_TARGET} PRIVATE -Wno-unused-parameter -Werror)

  add_dependencies(sct ${SCT_TARGET})

  if (NOT SCT_NO_CTEST)
    add_test(NAME ${SCT_TARGET} COMMAND ${SCT_TARGET})
    set_property(TEST ${SCT_TARGET} PROPERTY LABELS sct)
    if (NO_PARALLEL)
      set_property(TEST ${SCT_TARGET} PROPERTY RUN_SERIAL TRUE)
    endif()
    if (USE_VALGRIND)
      add_test(
        NAME ${SCT_TARGET}_vg
        COMMAND ${VALGRIND_CMD} ${CMAKE_CURRENT_BINARY_DIR}/${SCT_TARGET}
      )
    endif()
  endif()

  install(TARGETS ${SCT_TARGET} DESTINATION share/test/bin/sct)

  if (STRIP_BINS)
    add_custom_command(TARGET ${SCT_TARGET} POST_BUILD COMMAND ${CMAKE_STRIP} --strip-all $<TARGET_FILE:${SCT_TARGET}>)
  endif()
endfunction()
