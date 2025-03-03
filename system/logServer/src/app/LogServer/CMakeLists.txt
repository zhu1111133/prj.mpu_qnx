# *************************************************************************
# *                                                                       *
# *                      ROBERT BOSCH GMBH                                *
# *                          STUTTGART                                    *
# *                                                                       *
# *          Alle Rechte vorbehalten - All rights reserved                *
# *                                                                       *
# *************************************************************************

project(logServer)
set(PROJECT_VERSION 0.0.1)

# include_directories(${CMAKE_CURRENT_SOURCE_DIR}/Common/)

# set(COMPONENT_LIST FSILogServer LCMLogServer LogManagementServer MCULogServer ShadowLogServer)

if("${PLATFORM_VAR}" MATCHES "J6E")
    set(COMPONENT_LIST LCMLogServer LogManagementServer MCULogServer ShadowLogServer)
elseif("${PLATFORM_VAR}" MATCHES "J6M")
    set(COMPONENT_LIST LCMLogServer LogManagementServer MCULogServer ShadowLogServer)
elseif("${PLATFORM_VAR}" MATCHES "ORIN")
    set(COMPONENT_LIST FSILogServer LCMLogServer LogManagementServer MCULogServer ShadowLogServer)
    add_definitions("-D__LOG_SERVER_ORIN__")
endif()



foreach (COMPONENT ${COMPONENT_LIST})
    include_directories(Components/${COMPONENT}/inc/)
endforeach ()

foreach (COMPONENT ${COMPONENT_LIST})
    message(STATUS Components/${COMPONENT})
    add_subdirectory(Components/${COMPONENT})
endforeach ()

add_subdirectory(Executable)


