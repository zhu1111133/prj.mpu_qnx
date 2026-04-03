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

set(COMPONENT_LIST FunctionManager UcmmRequester BootChainProvider VdaRequester VsmRequester DiagProvider VehicleDataRequester
#DaProvider StmRequester UcmmRequester VariantRequester VehicleDataRequester VdaRequester VsmRequester DiagRequester DiagProvider SecurityRequester BootChainProvider
)

foreach (COMPONENT ${COMPONENT_LIST})
    include_directories(Components/${COMPONENT}/inc/)
endforeach ()

foreach (COMPONENT ${COMPONENT_LIST})
    message(STATUS Components/${COMPONENT})
    add_subdirectory(Components/${COMPONENT})
endforeach ()

include_directories(Components/TestClient/inc/)
add_subdirectory(Components/TestClient)

add_subdirectory(Executable)


