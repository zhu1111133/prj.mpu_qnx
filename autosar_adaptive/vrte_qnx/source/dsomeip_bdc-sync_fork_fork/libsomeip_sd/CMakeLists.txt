cmake_minimum_required(VERSION 3.12)

set(COM-SOMEIP_PROJECT_VERSION 0.1.0)
project(com-someip VERSION ${COM-SOMEIP_PROJECT_VERSION})
set(LIBRARY_NAME "com-someip-sd")

message(STATUS "#########")
message(STATUS "In: ${LIBRARY_NAME}")

add_library(${LIBRARY_NAME} SHARED)

file(GLOB public_headers include/*.h)

target_include_directories(${LIBRARY_NAME}
  PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/include
  PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/../libsomeip/include/com-someip
    ${CMAKE_CURRENT_SOURCE_DIR}/include/internal
  )

set(someip_sd_module_list 
  "message"
  "routing"
  "runtime"
  "service_discovery"
  )

file(GLOB_RECURSE target src/service_discovery_manager.cpp)
target_sources(${LIBRARY_NAME} PRIVATE ${target})

foreach(someip_sd_module IN LISTS someip_sd_module_list)
  target_include_directories(${LIBRARY_NAME} PRIVATE ${someip_sd_module}/include)
  file(GLOB_RECURSE target ${someip_sd_module}/*.cpp)
  target_sources(${LIBRARY_NAME} PRIVATE ${target})
endforeach()

set(someip_module_list 
  "common"
  "communicator"
  "logging"
  "message"
  "thread"
  )

foreach(someip_module IN LISTS someip_module_list)
  target_include_directories(${LIBRARY_NAME} PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/../libsomeip/${someip_module}/include)
  file(GLOB_RECURSE target ../libsomeip/${someip_module}/*.cpp)
  list(REMOVE_ITEM target 
    ${CMAKE_CURRENT_SOURCE_DIR}/../libsomeip/communicator/src/accumulation_handler.cpp 
    ${CMAKE_CURRENT_SOURCE_DIR}/../libsomeip/communicator/src/tcp_communicator.cpp 
    ${CMAKE_CURRENT_SOURCE_DIR}/../libsomeip/communicator/src/tcp_handler.cpp 
    ${CMAKE_CURRENT_SOURCE_DIR}/../libsomeip/communicator/src/tp_handler.cpp
  )
  target_sources(${LIBRARY_NAME} PRIVATE ${target})
endforeach()

target_link_libraries (${LIBRARY_NAME}
INTERFACE
)

install(TARGETS com-someip-sd
  LIBRARY       DESTINATION lib
)