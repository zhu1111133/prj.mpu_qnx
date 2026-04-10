# *************************************************************************
# *                                                                       *
# *                      ROBERT BOSCH GMBH                                *
# *                          STUTTGART                                    *
# *                                                                       *
# *          Alle Rechte vorbehalten - All rights reserved                *
# *                                                                       *
# *************************************************************************

project(otaclient)
set(PROJECT_VERSION 0.0.1)

include_directories(${CMAKE_CURRENT_SOURCE_DIR}/Common/)
# Option flags for enabling features
option(Enable_DoipFlash "Enable DoIP Flash functionality" ON)
option(Enable_CANFlash "Enable CAN Flash functionality" OFF)

# Set macros if flags are enabled
if(Enable_DoipFlash)
    add_definitions(-DEnable_DoipFlash)
endif()
if(Enable_CANFlash)
    add_definitions(-DEnable_CANFlash)
endif()


# Set COMPONENT_LIST, add McuCanFlash if CANFlash enabled, DiagProvider if DoipFlash enabled, or both if both enabled
if(Enable_CANFlash AND Enable_DoipFlash)
    set(COMPONENT_LIST FunctionManager UcmmRequester BootChainProvider VdaRequester VsmRequester VehicleDataRequester StmRequester SecRequester McuCanFlash DiagProvider)
elseif(Enable_CANFlash)
    set(COMPONENT_LIST FunctionManager UcmmRequester BootChainProvider VdaRequester VsmRequester VehicleDataRequester StmRequester SecRequester McuCanFlash)
elseif(Enable_DoipFlash)
    set(COMPONENT_LIST FunctionManager UcmmRequester BootChainProvider VdaRequester VsmRequester VehicleDataRequester StmRequester SecRequester DiagProvider)
else()
    set(COMPONENT_LIST FunctionManager UcmmRequester BootChainProvider VdaRequester VsmRequester VehicleDataRequester StmRequester SecRequester)
endif()

foreach (COMPONENT ${COMPONENT_LIST})
    include_directories(Components/${COMPONENT}/inc/)
endforeach ()

foreach (COMPONENT ${COMPONENT_LIST})
    message(STATUS Components/${COMPONENT})
    add_subdirectory(Components/${COMPONENT})
endforeach ()

add_subdirectory(Executable)


