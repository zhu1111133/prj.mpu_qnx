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
include_directories(${CMAKE_CURRENT_SOURCE_DIR}/Components/FunctionManager/inc)

set(COMPONENT_LIST FunctionManager DiagProviderBootChainProvider
#DaProvider StmRequester UcmmRequester VariantRequester VehicleDataRequester VdaRequester VsmRequester DiagRequester DiagProvider SecurityRequester
)

foreach (COMPONENT ${COMPONENT_LIST})
    include_directories(Components/${COMPONENT}/inc/)
endforeach ()

foreach (COMPONENT ${COMPONENT_LIST})
    message(STATUS Components/${COMPONENT})
    add_subdirectory(Components/${COMPONENT})
endforeach ()

add_subdirectory(Executable)


