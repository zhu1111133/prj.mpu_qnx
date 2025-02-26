# **************************************************************************************************
# COPYRIGHT RESERVED, Robert Bosch GmbH, 2022. All rights reserved.
# The reproduction, distribution and utilization of this document as well as the communication of
# its contents to others without explicit authorization is prohibited. Offenders will be held liable
# for the payment of damages.
# All rights reserved in the event of the grant of a patent, utility model or design.
# **************************************************************************************************

file(RELATIVE_PATH NAME ${CMAKE_SOURCE_DIR}/tests/VRTE_BT ${CMAKE_CURRENT_SOURCE_DIR})

set(MACHINE_NAME "LogCfgAdaptorLoadMultipleClusters_M")
set(SWCL_LIST "swclA" "swclB")
cfg_bt(
    NAME
        ${NAME}
    MACHINE_NAME
        ${MACHINE_NAME}
    SRC
        ${NAME}.cpp
    SWCL_LIST
        ${SWCL_LIST}
)
