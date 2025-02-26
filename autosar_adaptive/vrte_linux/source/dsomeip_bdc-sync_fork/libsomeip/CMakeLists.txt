cmake_minimum_required(VERSION 3.12)

set(COM-SOMEIP_PROJECT_VERSION 0.1.0)
project(com-someip VERSION ${COM-SOMEIP_PROJECT_VERSION})
set(LIBRARY_NAME "com-someip")

message(STATUS "#########")
message(STATUS "In: ${LIBRARY_NAME}")

add_library(${LIBRARY_NAME} SHARED)

file(GLOB public_headers include/com-someip/*.h)

target_include_directories(${LIBRARY_NAME}
  PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/include/com-someip
  PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/../libsomeip_sd/include
    ${CMAKE_CURRENT_SOURCE_DIR}/include/com-someip/internal
  INTERFACE
    ${CMAKE_CURRENT_SOURCE_DIR}/include
  )

set(someip_module_list 
  "logging"
  "common"
  "communicator"
  "message"
  "routing"
  "runtime"
  "thread"
  )

foreach(someip_module IN LISTS someip_module_list)
  target_include_directories(${LIBRARY_NAME} PRIVATE ${someip_module}/include)
  file(GLOB_RECURSE target ${someip_module}/*.cpp)
  target_sources(${LIBRARY_NAME} PRIVATE ${target})
endforeach()

target_link_libraries (${LIBRARY_NAME}
INTERFACE
  com-someip-sd
)

install(TARGETS com-someip
  LIBRARY       DESTINATION lib
)

install(FILES ${public_headers}
  DESTINATION include/com-someip
)