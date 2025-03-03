# @copyright 2022 DENSO CORPORATION. All rights reserved.

set(APP_NAME "crypto_daemon")

find_package(exm-executionclient-lib CONFIG REQUIRED)

if(${USE_UCM})
  add_compile_definitions("USE_UCM")
  find_package(ucms-ipc CONFIG REQUIRED)
  message(STATUS "ucm-ipc was found")
  set(UCM_LIB "UCMS::ucm-aap-ipc_cxx")
endif()

# include all daemon sources for build
file(GLOB_RECURSE SOURCES ${CMAKE_CURRENT_SOURCE_DIR}/*.cpp)

if(NOT ${USE_UCM})
  list(FILTER SOURCES EXCLUDE REGEX ".*/exe/UcmTriggerReceiver.cpp")
endif()

add_executable(${APP_NAME} ${SOURCES})

target_compile_options(${APP_NAME} PRIVATE "-Werror")

target_include_directories(${APP_NAME}
  PUBLIC
  $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/svc>

  PRIVATE
  ${exm-executionclient-lib_INCLUDE_DIRS}

  INTERFACE
  ${core-types_INCLUDE_DIRS}
  ${flatbuffers_INCLUDE_DIR}
)

target_link_libraries(${APP_NAME}
  PRIVATE
  crypto_server_ipc
  crypto_daemon_lib
  ${exm-executionclient-lib_LIBRARIES}
  ${core-types_LIBRARIES}
  ${UCM_LIB}
  importfmt_xaap
)

file(
  COPY "${CMAKE_SOURCE_DIR}/tools/GenCertMaterialBin_RB/_gen/"
  DESTINATION ${CMAKE_CURRENT_BINARY_DIR}/certstore
  FILES_MATCHING
  PATTERN "*.bin"
)

#installs the crypto daemon in this case
install(
  TARGETS ${APP_NAME}
  DESTINATION ${APP_NAME}/bin
)

if (STRIP_BINS)
  add_custom_command(
    TARGET ${APP_NAME}
    POST_BUILD
    COMMAND ${CMAKE_STRIP} --strip-all $<TARGET_FILE:${APP_NAME}>
  )
endif()
