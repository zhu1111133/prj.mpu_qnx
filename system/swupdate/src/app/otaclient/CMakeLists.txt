# *************************************************************************
# *                                                                       *
# *                      ROBERT BOSCH GMBH                                *
# *                          STUTTGART                                    *
# *                                                                       *
# *          Alle Rechte vorbehalten - All rights reserved                *
# *                                                                       *
# *************************************************************************

#set(PROJECT_VERSION 0.0.1)
include_directories(${PROJ_ROOT}/system/swupdate/src/app/)
include_directories(${PROJ_ROOT}/system/swupdate/src/app/gen/)
include_directories(${PROJ_ROOT}/system/swupdate/src/app/gen/ara/ucm/pkgmgr/vdi)
include_directories(${PROJ_ROOT}/system/swupdate/src/app/gen/ara/ucm/pkgmgr/)
include_directories(${PROJ_ROOT}/system/swupdate/src/app/gen/ara/ucm/vpkgmgr/)
include_directories(${CMAKE_CURRENT_SOURCE_DIR}/Common/)
#include_directories(${CMAKE_CURRENT_SOURCE_DIR}/gtest/mocks/vrte_if/)
#include_directories(${CMAKE_CURRENT_SOURCE_DIR}/gtest/mocks/vrte_if/ara/ucm/)
#include_directories(${CMAKE_CURRENT_SOURCE_DIR}/gtest/mocks/vrte_if/ara/ucm/pkgmgr/vdi/)



#set(COMPONENT_LIST FunctionManager DaProvider StmRequester UcmmRequester VariantRequester VehicleDataRequester VdaRequester VsmRequester DiagRequester DiagProvider SecurityRequester BootChainProvider)
#set(COMPONENT_LIST FunctionManager UcmmRequester)
set(COMPONENT_LIST FunctionManager StmRequester)


foreach (COMPONENT ${COMPONENT_LIST})
    include_directories(Components/${COMPONENT}/inc/)
endforeach ()

foreach (COMPONENT ${COMPONENT_LIST})
    message(STATUS Components/${COMPONENT})
    add_subdirectory(Components/${COMPONENT})
endforeach ()

#add_subdirectory(gtest)

