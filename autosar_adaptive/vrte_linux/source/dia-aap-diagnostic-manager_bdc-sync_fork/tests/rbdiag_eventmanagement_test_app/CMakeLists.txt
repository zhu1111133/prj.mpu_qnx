# @copyright 2021-2023 Robert Bosch GmbH. All rights reserved.

cmake_minimum_required (VERSION 3.3)
project(RbdiagEventmanagementTestApp)

add_executable(RbdiagEventmanagementTestApp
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

find_package(Flatbuffers REQUIRED)

# Create the header(s) for EventTestAppData
flatbuffers_generate_headers(
    TARGET
        RbdiagEventmanagementTestApp_flatbuffer_headers
    SCHEMAS
        src/EventTestAppData.fbs
    OUTPUT_DIR
        "${CMAKE_CURRENT_BINARY_DIR}/flatbuffer"
)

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

install(
   TARGETS RbdiagEventmanagementTestApp
   RUNTIME
      DESTINATION share/test
      COMPONENT bintest
)

install(
   FILES
      config/EventmanagementTestAppConfig.json
      config/EventmanagementTestAppConfig_EventInfo.json
      src/EventTestAppData.fbs
   DESTINATION share/test
   COMPONENT bintest
)