# Adapters for packages, which we depend upon.
#

find_package(log-framework-if  CONFIG REQUIRED)
if(LOG_FRAMEWORK_IF_FOUND)
    message(STATUS "ARA Log found")
 #  target_include_directories(${LOG_FRAMEWORK_IF_INCLUDE_DIRS})
   include_directories(${LOG_FRAMEWORK_IF_INCLUDE_DIRS})
   #target_link_libraries("${LOG_FRAMEWORK_IF_LIBRARIES}")
   message(STATUS "LOG_FRAMEWORK_IF_INCLUDE_DIRS: ${LOG_FRAMEWORK_IF_INCLUDE_DIRS}")
   message(STATUS "LOG_FRAMEWORK_IF_LIBRARIES: ${LOG_FRAMEWORK_IF_LIBRARIES}")
else()
    message(FATAL_ERROR "ARA Log not found!")
endif()

find_package(exm-executionclient-lib CONFIG REQUIRED)
if(EXM_EXECUTIONCLIENT_LIB_FOUND)
    message(STATUS "exm-executionclient-lib found")
    include_directories(${EXM_EXECUTIONCLIENT_LIB_INCLUDE_DIRS})
    message(STATUS "EXM_EXECUTIONCLIENT_LIB_INCLUDE_DIRS: ${EXM_EXECUTIONCLIENT_LIB_INCLUDE_DIRS}")
    message(STATUS "EXM_EXECUTIONCLIENT_LIB_LIBRARIES: ${EXM_EXECUTIONCLIENT_LIB_LIBRARIES}")
else()
    message(FATAL_ERROR "exm-executionclient-lib not found!")
endif()

find_package(com-communication-manager CONFIG REQUIRED)
if(com-communication-manager_FOUND)
    message(STATUS "com-communication-manager was found")
else()
    message(FATAL_ERROR "com-communication-manager was not found!")
endif()
message(STATUS "com-communication-manager_INCLUDE_DIRS: ${com-communication-manager_INCLUDE_DIRS}")
message(STATUS "com-communication-manager_LIBRARY_DIRS: ${com-communication-manager_LIBRARY_DIRS}")
message(STATUS "com-communication-manager_LIBRARIES: ${com-communication-manager_LIBRARIES}")
message(STATUS "com-communication-manager_DIR: ${com-communication-manager_DIR}")

find_package(core-types REQUIRED)
if(CORE_TYPES_FOUND)
    message(STATUS "core-types was found")
else()
    message(FATAL_ERROR "core-types was not found!")
endif()

find_package(safe-json-parser-lib REQUIRED)
if(SAFE_JSON_PARSER_LIB_FOUND)
    message(STATUS "safe-json-parser-lib was found")
    message(STATUS "SAFE_JSON_PARSER_LIB_INCLUDE_DIRS: ${SAFE_JSON_PARSER_LIB_INCLUDE_DIRS}")
    message(STATUS "SAFE_JSON_PARSER_LIB_LIBRARIES: ${SAFE_JSON_PARSER_LIB_LIBRARIES}")
else()
    message(FATAL_ERROR "safe-json-parser-lib was not found!")
endif()

find_package(flatcfg-lib REQUIRED QUIET)
#add_library(flatcfg-lib INTERFACE)
#target_link_libraries(flatcfg-lib
#    INTERFACE
#    ${flatcfg-lib_LIBRARIES}
#)
#target_include_directories(flatcfg-lib
#    INTERFACE
#    ${flatcfg-lib_INCLUDE_DIRS}
#)
find_program(FLATBUFFERS_FLATC_EXECUTABLE NAMES flatc)

if (${CMAKE_SYSTEM_NAME} MATCHES "Linux")
    set(OTHER_LIBS "-lpthread -lrt")
endif ()

if (${CMAKE_SYSTEM_NAME} MATCHES "QNX")
    set(OTHER_LIBS "socket")
endif ()
