#=====================================================================================
# C O P Y R I G H T
#-------------------------------------------------------------------------------------
# © [2023] Robert Bosch GmbH and DENSO CORPORATION. All rights reserved.
#
# The reproduction, distribution and utilization of this file as
# well as the communication of its contents to others without express
# authorization is prohibited. Offenders will be held liable for the
# payment of damages. All rights reserved in the event of the grant
# of a patent, utility model or design.
#=====================================================================================

if(WITH_TSYNC_LIB)
        install(FILES
                ${CMAKE_CURRENT_SOURCE_DIR}/TSYNC_MACHINE.ecucfgdsl
                DESTINATION ${DSL_INSTALL_DIR}
                COMPONENT library
                )
endif()
