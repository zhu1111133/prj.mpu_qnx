

add_library(pipc_logger OBJECT EXCLUDE_FROM_ALL
    logger.cpp
)

target_include_directories(pipc_logger
  PUBLIC
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}>
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
)

if(PIPC_USE_ARA_DEPS)
target_link_libraries(pipc_logger
  PUBLIC
  pipc-log-framework-if
)
endif()


install(DIRECTORY include/ DESTINATION include/ COMPONENT lib.dev)