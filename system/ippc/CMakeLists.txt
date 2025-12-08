cmake_minimum_required(VERSION 3.16)
project(ippc C CXX)
set (IPPC_LIB_SOURCES)
list (APPEND IPPC_LIB_SOURCES src/ippc/ippc_buffer.c)
list (APPEND IPPC_LIB_SOURCES src/ippc/ippc_buffer_meta.c)
list (APPEND IPPC_LIB_SOURCES src/ippc/ippc_error_buffer.c)
list (APPEND IPPC_LIB_SOURCES src/ippc/ippc_receiver.c)
list (APPEND IPPC_LIB_SOURCES src/ippc/ippc_receiver_meta.c)
list (APPEND IPPC_LIB_SOURCES src/ippc/ippc_sender.c)
list (APPEND IPPC_LIB_SOURCES src/ippc/ippc_sender_meta.c)
list (APPEND IPPC_LIB_SOURCES src/ippc_registry/ippc_registry.c)
list (APPEND IPPC_LIB_SOURCES src/ippc_registry/ippc_registry_meta.c)
list (APPEND IPPC_LIB_SOURCES src/ippc_shm/ippc_alloc.c)
list (APPEND IPPC_LIB_SOURCES src/ippc_shm/ippc_shm_handler.c)
list (APPEND IPPC_LIB_SOURCES src/ippc_mta/ippc_observer.c)

if(NOT ${TARGET} MATCHES "baremetal")
    list (APPEND IPPC_LIB_SOURCES src/ippc_shm/ippc_shm.c)
	list (APPEND IPPC_LIB_SOURCES src/ippc_shm/ippc_shm_sync.c)
endif()

if(${TARGET} MATCHES "armv7-r")
    list (APPEND IPPC_LIB_SOURCES src/ippc_hw/ippc_hw_armv7-r.S)
elseif(${TARGET} MATCHES "armv8-a")
    list (APPEND IPPC_LIB_SOURCES src/ippc_hw/ippc_hw_armv8-a.S)
endif()

add_library(ippc STATIC ${IPPC_LIB_SOURCES})

target_include_directories(ippc PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/inc )

# Optional: compiler-specific flags
if(CMAKE_CXX_COMPILER_ID STREQUAL "GHS")
    target_compile_options(ippc PRIVATE -O2)
elseif(CMAKE_CXX_COMPILER_ID STREQUAL "QCC")
    target_compile_options(ippc PRIVATE -O2)
endif()

install(TARGETS ippc
    ARCHIVE DESTINATION lib
    LIBRARY DESTINATION lib
)

install(DIRECTORY inc/
    DESTINATION include
)
