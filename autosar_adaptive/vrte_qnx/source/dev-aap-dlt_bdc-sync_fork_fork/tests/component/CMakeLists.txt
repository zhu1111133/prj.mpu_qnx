# **************************************************************************************************
# COPYRIGHT RESERVED, Robert Bosch GmbH, 2022. All rights reserved.
# The reproduction, distribution and utilization of this document as well as the communication of
# its contents to others without explicit authorization is prohibited. Offenders will be held liable
# for the payment of damages.
# All rights reserved in the event of the grant of a patent, utility model or design.
# **************************************************************************************************

if(WITH_BOSCH_CFG)
    add_subdirectory(flatcfg)
endif()

add_subdirectory(lib)
add_subdirectory(system)
add_subdirectory(logstorage)
add_subdirectory(dlt-logd-converter)
