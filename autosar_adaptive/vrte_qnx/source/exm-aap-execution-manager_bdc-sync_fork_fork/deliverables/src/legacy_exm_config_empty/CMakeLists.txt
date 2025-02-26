

#=====================================================================================
# C O P Y R I G H T
#-------------------------------------------------------------------------------------
# © 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
#
# The reproduction, distribution and utilization of this file as
# well as the communication of its contents to others without express
# authorization is prohibited. Offenders will be held liable for the
# payment of damages. All rights reserved in the event of the grant
# of a patent, utility model or design.
#=====================================================================================

add_library(ExMConfig_Legacy SHARED
    src/ExMConfig.cpp
    src/ErrorHook.cpp
)

add_library(EXM::LEGACY_CONFIG ALIAS ExMConfig_Legacy)

set_target_properties(ExMConfig_Legacy PROPERTIES OUTPUT_NAME "ExMConfig")

target_include_directories(ExMConfig_Legacy BEFORE PRIVATE
    ./inc
    ../utils/inc
    ../rep/inc
    ../ldr/inc
    ../log/inc
    ../function_group_accessor/inc
)

set(UT_LIBPATH "${CMAKE_SOURCE_DIR}/_ut_libs")
file(MAKE_DIRECTORY ${UT_LIBPATH})
install(TARGETS ExMConfig_Legacy LIBRARY DESTINATION ${UT_LIBPATH})

if(TARGET exm_state_client)
    install(TARGETS ExMConfig_Legacy DESTINATION _ut_libs COMPONENT exm_state_client)
endif()