
add_subdirectory(e2e)
add_subdirectory(field)
add_subdirectory(daemon)
add_subdirectory(loan)
add_subdirectory(mocks)
add_subdirectory(network)
add_subdirectory(pimp)
add_subdirectory(pipc)
add_subdirectory(proc_reg)
add_subdirectory(protocol)
add_subdirectory(psx)
add_subdirectory(pub_sub)
if (${CMAKE_SYSTEM_NAME} STREQUAL "QNX")
    add_subdirectory(qnx)
endif()
add_subdirectory(queue)
add_subdirectory(rpc)
add_subdirectory(rte)
add_subdirectory(sd)
add_subdirectory(session)
add_subdirectory(shmem)
add_subdirectory(transport)
add_subdirectory(utils)

# !WORKAROUND!
# ctchota library is currently not fetched as a prebuild conan package (which should be the case).
# The library is required to collect code coverage information while running the unit tests.
# Ideally it shall be available for all variants but this is not the case.
# Install is required as from the build job only the _bin folder is forwarded to the unit test job.
# Alternatively the unit test could be build in the unit test job.
install(FILES ../../_build/tests/libctchota.so DESTINATION VRTE_UT/lib OPTIONAL)
install(FILES ../../_build/ALL.sym DESTINATION VRTE_UT/coverage OPTIONAL)
