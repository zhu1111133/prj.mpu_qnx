# @copyright 2021-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

cmake_minimum_required (VERSION 3.13)
project(RbdiagEventmanagementTestApp)

add_dependencies(bt RbdiagEventmanagementTestApp)

add_executable(RbdiagEventmanagementTestApp EXCLUDE_FROM_ALL
    src/DemTestAppDtcInformation.cpp
    src/DemTestAppDtcInformation.h
    src/DemTestAppEvent.cpp
    src/DemTestAppEvent.h
    src/DemTestAppGeneric.cpp
    src/DemTestAppGeneric.h
    src/DemTestAppMonitor.cpp
    src/DemTestAppMonitor.h
    src/DemTestAppOperationCycle.cpp
    src/DemTestAppOperationCycle.h
    src/DemTestAppCondition.cpp
    src/DemTestAppCondition.h
    src/DemTestAppProtocolHandler.cpp
    src/DemTestAppProtocolHandler.h
    src/main.cpp
)

# Treat warnings as errors
target_compile_options(RbdiagEventmanagementTestApp PRIVATE
    "$<${COMPILER_SUPPORTS_WERROR}:-Werror>"
)

target_include_directories(RbdiagEventmanagementTestApp
    PRIVATE
    src
)

# flatbuffers generate header
set(flatbuffer_gen_dir       "${CMAKE_CURRENT_BINARY_DIR}/_gen_flatbuffer")
set(schema_file              "${CMAKE_CURRENT_SOURCE_DIR}/src/EventTestAppData.fbs")
set(flatbuffer_gen_file      "${flatbuffer_gen_dir}/EventTestAppData_generated.h")

message(STATUS ">>>> --------------------------------------------------")
message(STATUS ">>>> Executing custom command:                         ")
message(STATUS ">>>>       flatc -c                                    ")
message(STATUS ">>>>             -o ${flatbuffer_gen_dir}              ")
message(STATUS ">>>>             ${schema_file}                        ")
message(STATUS ">>>> Output: ${flatbuffer_gen_file}                    ")
message(STATUS ">>>> --------------------------------------------------")

add_custom_command(
    VERBATIM
    OUTPUT ${flatbuffer_gen_file}
    COMMAND flatc -c -o ${flatbuffer_gen_dir} ${schema_file}
    DEPENDS "${schema_file}"
    COMMENT "Generating flatcfg header file ${flatbuffer_gen_file}"
)

add_library(RbdiagEventmanagementTestApp_flatbuffer_headers INTERFACE)
target_sources(
    RbdiagEventmanagementTestApp_flatbuffer_headers
    PRIVATE
      ${flatbuffer_gen_file}
)

add_custom_target(
    RbdiagEventmanagementTestApp_flatbuffer_headers_target
    DEPENDS
      ${flatbuffer_gen_file}
)

# Ensures that the headers are generated even if they are linked to a target outside of the current CMakeLists/directory
add_dependencies(RbdiagEventmanagementTestApp_flatbuffer_headers RbdiagEventmanagementTestApp_flatbuffer_headers_target)

target_include_directories(
    RbdiagEventmanagementTestApp_flatbuffer_headers
    INTERFACE
      "${flatbuffer_gen_dir}"
)
# flatbuffers end

target_link_libraries(RbdiagEventmanagementTestApp
    PRIVATE
    ${DIA_DIAGNOSTIC_MANAGER_LIB_RB_DIAG}
    ${com-communication-manager_LIBRARIES}
    ${core-types_LIBRARIES}
    ${EXM_EXECUTIONCLIENT_LIB_LIBRARIES}
    "$<$<PLATFORM_ID:QNX>:socket>"
    Threads::Threads
    RbdiagEventmanagementTestApp_flatbuffer_headers
)
