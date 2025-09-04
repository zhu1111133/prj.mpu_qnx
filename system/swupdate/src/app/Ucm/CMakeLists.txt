# *************************************************************************
# *                                                                       *
# *                      ROBERT BOSCH GMBH                                *
# *                          STUTTGART                                    *
# *                                                                       *
# *          Alle Rechte vorbehalten - All rights reserved                *
# *                                                                       *
# *************************************************************************

#project(pkgMgr)
#set(PROJECT_VERSION 0.0.1)
include_directories(${PROJ_ROOT}/system/swupdate/src/app/)
include_directories(${PROJ_ROOT}/system/swupdate/src/app/Ucm/Components/)
include_directories(${PROJ_ROOT}/system/swupdate/src/app/gen/)
include_directories(${PROJ_ROOT}/system/swupdate/src/app/gen/ara/ucm/pkgmgr/vdi)
include_directories(${PROJ_ROOT}/system/swupdate/src/app/gen/ara/ucm/pkgmgr/)
include_directories(${PROJ_ROOT}/system/swupdate/src/app/gen/ara/ucm/vpkgmgr/)
include_directories(${CMAKE_CURRENT_SOURCE_DIR}/Common/)

#set(COMPONENT_LIST DriveUpdater PkgFunctionManager UcmProvider) #UcmStmRequester)
set(COMPONENT_LIST PkgFunctionManager)

foreach (COMPONENT ${COMPONENT_LIST})
    include_directories(Components/${COMPONENT}/inc/)
endforeach ()

foreach (COMPONENT ${COMPONENT_LIST})
    message(STATUS Components/${COMPONENT})
    add_subdirectory(Components/${COMPONENT})
endforeach ()

#add_subdirectory(Executable)
#add_subdirectory(Package)
