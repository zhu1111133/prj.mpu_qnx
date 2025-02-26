# Enable -Wold-style-cast just for src due to pre-processor macros in system headers and other tests using old-style-casts in the test folder. Those sections are not enforced to omit old-style-casts.
add_compile_options($<$<COMPILE_LANGUAGE:CXX>:-Wold-style-cast>)

# Add all sources of our COM lib
# TODO: Separate libs and binaries?

add_subdirectory(ara_com)
add_subdirectory(binding)
add_subdirectory(binding_pipc)
add_subdirectory(config)
add_subdirectory(daemon)
add_subdirectory(e2e)
add_subdirectory(internal)
add_subdirectory(s2s)
add_subdirectory(sd)
add_subdirectory(secoc)
add_subdirectory(serializer)
add_subdirectory(service_deployment)
add_subdirectory(someip)
add_subdirectory(utils)

# Define the com user lib for external linkage.

add_library(com-communication-manager
    $<TARGET_PROPERTY:com_internal,SOURCES>
)

target_link_libraries(com-communication-manager
    PUBLIC
        Threads::Threads
        $<$<PLATFORM_ID:Linux>:rt>
        $<BUILD_INTERFACE:com_internal>
        $<BUILD_INTERFACE:com_secoc_comapi>
        $<INSTALL_INTERFACE:pipc>
)

target_include_directories(com-communication-manager
    PUBLIC
        $<INSTALL_INTERFACE:include/com>
        $<INSTALL_INTERFACE:include>
)

install(
    TARGETS
        com-communication-manager
    EXPORT com-communication-managerTargets
    COMPONENT lib.dev
)
