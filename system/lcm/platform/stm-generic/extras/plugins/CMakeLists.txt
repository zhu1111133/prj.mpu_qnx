add_custom_target(stm-plugins)

include(plugin)
include(stateMachineGenerator)

add_subdirectory(external_interfaces)
add_subdirectory(fgm)
add_subdirectory(phm)
