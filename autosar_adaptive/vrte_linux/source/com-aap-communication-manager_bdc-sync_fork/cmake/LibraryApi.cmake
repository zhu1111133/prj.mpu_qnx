# Helper functions for easier usage of library targets

# Link against the include directories of the given targets.
#
# This function does not link against a target completely, but only includes the
# include directories required for compiling against it. Useful for UTs, if you need the headers but
# want to stub the actual objects.
# TODO: Check if we need to forward additional options such as AFTER|BEFORE or PRIVATE
function(target_link_include_directories target)
    foreach(lib ${ARGN})
        target_include_directories(${target} PUBLIC $<TARGET_PROPERTY:${lib},INTERFACE_INCLUDE_DIRECTORIES>)
        target_include_directories(${target} PUBLIC $<TARGET_PROPERTY:${lib},INCLUDE_DIRECTORIES>)
    endforeach()
endfunction()
