# TODO: Rework daemon PoC
# add_subdirectory(daemon)
add_subdirectory(pimp)
add_subdirectory(protocol)
add_subdirectory(pub_sub)
add_subdirectory(rpc)
add_subdirectory(rte)
add_subdirectory(shmem)

# !WORKAROUND!
# ctchota library is currently not fetched as a prebuild conan package (which should be the case).
# Ideally it shall be available for all variants but this is not the case.
# Install is required as from the build job only the _bin folder is forwarded to the component test job.
install(FILES ../../_build/tests/libctchota.so DESTINATION VRTE_CT/lib OPTIONAL)
