
add_library(pipc_proc_reg OBJECT EXCLUDE_FROM_ALL
  ${PIPC_SYSTEM_NAME}/Client.cpp  
  ${PIPC_SYSTEM_NAME}/Server.cpp
)

target_include_directories(pipc_proc_reg
  PUBLIC
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/${PIPC_SYSTEM_NAME}/include>
  PRIVATE
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/${PIPC_SYSTEM_NAME}>
)

# Linux uses GNU extensions, we can't be pedantic
if (${PIPC_SYSTEM_NAME} STREQUAL "linux")
  target_compile_options(pipc_proc_reg PRIVATE "-Wno-pedantic")
else()
  # Workaround for clangd parser issues with QNX,
  # as long as we can't make clangd recognize qcc's options directly
  target_include_directories(pipc_proc_reg
    PUBLIC
      $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/linux/include>
  )
endif()

target_link_libraries(pipc_proc_reg
  PUBLIC
    pipc_${PIPC_SYSTEM_NAME}
    pipc_utils
)

install(DIRECTORY include/ DESTINATION include/ COMPONENT lib.dev)
install(DIRECTORY ${PIPC_SYSTEM_NAME}/include/ DESTINATION include/ COMPONENT lib.dev)
