#=====================================================================================
# C O P Y R I G H T
#-------------------------------------------------------------------------------------
# © [2022-2023] Robert Bosch GmbH and DENSO CORPORATION. All rights reserved.
#
# The reproduction, distribution and utilization of this file as
# well as the communication of its contents to others without express
# authorization is prohibited. Offenders will be held liable for the
# payment of damages. All rights reserved in the event of the grant
# of a patent, utility model or design.
#=====================================================================================

# TODO: this should be removed once build requirements in system_variant_profiles use flatcfg 4.*
string(REGEX REPLACE "/3.*.*/vrte" "/4.0.3/vrte" FLATC "${FLATC}")

add_custom_command(
  OUTPUT ${CMAKE_CURRENT_BINARY_DIR}/log_flatcfg_generated.h
  COMMAND ${FLATC} -c ${CMAKE_CURRENT_SOURCE_DIR}/log_flatcfg.fbs --vrte-extension
  )

add_custom_target(
    generate-log-flatcfg-hdr
    DEPENDS ${CMAKE_CURRENT_BINARY_DIR}/log_flatcfg_generated.h
    )

add_library(log-cfg-model INTERFACE)
add_dependencies(log-cfg-model INTERFACE generate-log-flatcfg-hdr)
set_target_properties(log-cfg-model PROPERTIES LINKER_LANGUAGE CXX)
target_include_directories(log-cfg-model INTERFACE ${CMAKE_CURRENT_BINARY_DIR})
