set(PREFIX "${PROJECT_NAME}")
set(APP_NAME "crypto_daemon")

message(STATUS "Configure ${APP_NAME} in ${CMAKE_BUILD_TYPE}")

find_package(exm-executionclient-lib CONFIG REQUIRED)
if(exm-executionclient-lib_FOUND)
  message(STATUS "exm-executionclient-lib was found ")
else()
  message(FATAL_ERROR "exm-executionclient-lib was not found!")
endif()

message(STATUS "USE_UCM = ${USE_UCM}")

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
  ${EXM_EXECUTIONCLIENT_LIB_INCLUDE_DIRS}

  INTERFACE
  ${CORE_TYPES_INCLUDE_DIRS}
  ${FLATBUFFERS_INCLUDE_DIR}
)

target_link_libraries(${APP_NAME}
PRIVATE
crypto_server_ipc
crypto_daemon_lib
${EXM_EXECUTIONCLIENT_LIB_LIBRARIES}
${CORE_TYPES_LIBRARIES}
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
  DESTINATION ${PREFIX}/bin
)

if (STRIP_BINS)
  add_custom_command(
    TARGET ${APP_NAME}
    POST_BUILD
    COMMAND ${CMAKE_STRIP} --strip-all $<TARGET_FILE:${APP_NAME}>
  )
endif()
