# *************************************************************************
# *                                                                       *
# *                      ROBERT BOSCH GMBH                                *
# *                          STUTTGART                                    *
# *                                                                       *
# *          Alle Rechte vorbehalten - All rights reserved                *
# *                                                                       *
# *************************************************************************

#set(PROJECT_NAME "BSW")

message(STATUS "=====================Build Utils======================")

#if (ENABLE_AUTOSAR)
#    build_utility()
#endif (ENABLE_AUTOSAR)

#build_utility_without_autosar()

build_utility()
message(STATUS "=====================Build Utils End======================")