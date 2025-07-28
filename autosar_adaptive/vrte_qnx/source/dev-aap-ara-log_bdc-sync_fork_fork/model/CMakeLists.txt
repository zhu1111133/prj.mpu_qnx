#=========================================================================================================
# C O P Y R I G H T
#---------------------------------------------------------------------------------------------------------
# (c) [2022-2024] Robert Bosch GmbH and ETAS GmbH and DENSO CORPORATION. All rights reserved.
#
# The reproduction, distribution and utilization of this file as well as the communication of its contents
# to others without express authorization is prohibited. Offenders will be held liable for the payment of
# damages. All rights reserved in the event of the grant of a patent, utility model or design.
#=========================================================================================================

include(vrteb_fs_cli)
find_package(log-cfg-adaptor CONFIG REQUIRED) # Contains the LOG DSL files, to build flatbuffers cfg bin file below
message(HEADER_GEN_COMMAND="${VRTE_FS_PROCESSOR_CLI_EXE} flatc -cpp --scoped-enums -o ${CMAKE_CURRENT_BINARY_DIR} --dslfile ${LOG_CFG_ADAPTOR_DSL_DIR}/LOG_SWCL.ecucfgdsl")

# generate flatcfg header files
execute_process(COMMAND ${VRTE_FS_PROCESSOR_CLI_EXE} flatc -cpp --scoped-enums -o ${CMAKE_CURRENT_BINARY_DIR} --dslfile ${LOG_CFG_ADAPTOR_DSL_DIR}/LOG_SWCL.ecucfgdsl
  RESULT_VARIABLE _vrte_fs_return
)

if(NOT _vrte_fs_return EQUAL 0)
 message(FATAL_ERROR "generate header Error(${_vrte_fs_return}).")
endif()

add_custom_target(
    generate-log-flatcfg-hdr
    DEPENDS ${CMAKE_CURRENT_BINARY_DIR}/log_flatcfg_generated.h
    )

add_library(log-cfg-model INTERFACE)
add_dependencies(log-cfg-model INTERFACE generate-log-flatcfg-hdr)
set_target_properties(log-cfg-model PROPERTIES LINKER_LANGUAGE CXX)
target_include_directories(log-cfg-model INTERFACE ${CMAKE_CURRENT_BINARY_DIR})
