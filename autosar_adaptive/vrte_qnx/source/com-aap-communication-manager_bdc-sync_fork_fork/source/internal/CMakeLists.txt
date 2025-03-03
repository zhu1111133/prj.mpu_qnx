
# Define an INTERFACE com user lib as base for internal & external usage.
# HINT:
# We need an internal user lib version without the secoc comapi in order to
# use the comapi without incurring cyclic dependencies

add_library(com_internal INTERFACE)
target_link_libraries(com_internal
    INTERFACE
        Threads::Threads
        $<$<PLATFORM_ID:Linux>:rt>
        pipc
        ara_com
        binding
        binding_pipc
        com_config
        com_s2s
        com_sd
        com_utils
        com_e2e
        serializer
        service_deployment
)
target_sources(com_internal
    PRIVATE
        $<TARGET_OBJECTS:ara_com>
        $<TARGET_OBJECTS:binding>
        # Is INTERFACE lib
        # $<TARGET_OBJECTS:binding_pipc>
        $<TARGET_OBJECTS:com_config>
        $<TARGET_OBJECTS:com_s2s>
        $<TARGET_OBJECTS:com_sd>
        $<TARGET_OBJECTS:com_utils>
        $<TARGET_OBJECTS:com_e2e>
        # Is INTERFACE lib
        # $<TARGET_OBJECTS:serializer>
        # Is INTERFACE lib
        # $<TARGET_OBJECTS:service_deployment>
)

# Define the SHARED com user lib for internal linkage.

add_library(com_internal_shared
    $<TARGET_PROPERTY:com_internal,SOURCES>
)
target_link_libraries(com_internal_shared
    PUBLIC
        com_internal
)
# Name of the .so lib has to be identical, so our binaries work with both internal & external versions
set_target_properties(com_internal_shared PROPERTIES OUTPUT_NAME "com-communication-manager")
# The alias saves us from defining an additional variable for VrteComApi
add_library(COM::com-communication-manager ALIAS com_internal_shared)
