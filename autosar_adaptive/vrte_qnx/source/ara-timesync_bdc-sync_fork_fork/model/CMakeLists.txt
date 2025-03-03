# =================================================================================
#  C O P Y R I G H T
# ---------------------------------------------------------------------------------
# Copyright (c) 2022-2024 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
#
# The reproduction, distribution and utilization of this file as
# well as the communication of its contents to others without express
# authorization is prohibited. Offenders will be held liable for the
# payment of damages. All rights reserved in the event of the grant
# of a patent, utility model or design.
# =================================================================================

add_custom_command(
  OUTPUT ${CMAKE_CURRENT_BINARY_DIR}/tsync_flatcfg_generated.h
  COMMAND ${FLATC} -c ${CMAKE_CURRENT_SOURCE_DIR}/tsync_flatcfg.fbs --vrte-extension
  )

add_custom_target(
    generate-tsync-flatcfg-hdr
    DEPENDS ${CMAKE_CURRENT_BINARY_DIR}/tsync_flatcfg_generated.h
    )

add_library(tsync-cfg-model INTERFACE)
add_dependencies(tsync-cfg-model INTERFACE generate-tsync-flatcfg-hdr)
set_target_properties(tsync-cfg-model PROPERTIES LINKER_LANGUAGE CXX)
target_include_directories(tsync-cfg-model INTERFACE ${CMAKE_CURRENT_BINARY_DIR})
