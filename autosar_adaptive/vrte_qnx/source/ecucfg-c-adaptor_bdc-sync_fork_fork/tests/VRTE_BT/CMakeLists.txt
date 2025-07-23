# /*
# **********************************************************************************************************************
# *
# * COPYRIGHT RESERVED, Robert Bosch GmbH, 2021-2022. All rights reserved.
# * The reproduction, distribution and utilization of this document as well as the communication of its contents to
# * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
# * All rights reserved in the event of the grant of a patent, utility model or design.
# *
# **********************************************************************************************************************
# */

# load cfg-bt-testing cmake to build binary test with cfgs generator
include(${PROJECT_SOURCE_DIR}/tests/VRTE_BT/cfg-bt-testing.cmake)

macro(Add_BT BT_NAME)
    add_subdirectory("${BT_NAME}")
    list(APPEND ALL_BT "${BT_NAME}")
endmacro()

# add BT sub-directories
if(${ARA_VERSION} STREQUAL "ar-21-11")
    Add_BT(LogCfgAdaptorDaemonMode_BT)
    Add_BT(LogCfgAdaptorDefaultConfig_BT)
    Add_BT(LogCfgAdaptorMisMatchConfig_BT)
    Add_BT(LogCfgAdaptorLoadMultipleClusters_BT)
endif()

# Add the BTs as dependency to the build target
add_dependencies(build_BT ${ALL_BT})
