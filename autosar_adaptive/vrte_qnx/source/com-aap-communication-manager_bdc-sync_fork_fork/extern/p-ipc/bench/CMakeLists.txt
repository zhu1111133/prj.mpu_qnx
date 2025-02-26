link_libraries(bench_common)

# Currently lots of warnings in certain benchmarks
# Seems to be an internal problem of how google creates objects for template benchmarks
if ((${CMAKE_SYSTEM_NAME} STREQUAL "QNX" AND NOT ${QNX_COMPILER_VERSION} STREQUAL "5.4.0") OR (${CMAKE_SYSTEM_NAME} STREQUAL "Linux"))
        add_compile_options("-faligned-new")
endif()

add_subdirectory(common)
add_subdirectory(condvar_semaphore)
add_subdirectory(dummy)
add_subdirectory(memcpy)
add_subdirectory(mqueue)
add_subdirectory(mutex_semaphores)
add_subdirectory(pimp_pub_sub)
add_subdirectory(pimp_pub_sub_loan)
add_subdirectory(pimp_pub_sub_single_proc)
add_subdirectory(pimp_socket)
add_subdirectory(queue_spsc)
add_subdirectory(queue_mpmc)
add_subdirectory(stack_mpmc)
add_subdirectory(timer_signal)
add_subdirectory(uds_socket)


if (${CMAKE_SYSTEM_NAME} STREQUAL "QNX")
    add_subdirectory(qnxmp_pulse)
    add_subdirectory(qnxmp_socket)
endif()


if(PIPC_ENABLE_IOX_BENCHMARKS)
    add_subdirectory(iox_pub_sub)
    add_subdirectory(iox_socket)
endif()