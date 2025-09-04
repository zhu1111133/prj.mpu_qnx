# *************************************************************************
# *                                                                       *
# *                      ROBERT BOSCH GMBH                                *
# *                          STUTTGART                                    *
# *                                                                       *
# *          Alle Rechte vorbehalten - All rights reserved                *
# *                                                                       *
# *************************************************************************

#project(VpkgMgr)
#set(PROJECT_VERSION 0.0.1)
#/home/xbe3szh/Desktop/MPC4_QNX/apu/prj.mpu_qnx/system/swupdate/src/app
include_directories(${PROJ_ROOT}/system/swupdate/src/app/)
include_directories(${PROJ_ROOT}/system/swupdate/src/app/Ucmm/Components/)
include_directories(${PROJ_ROOT}/system/swupdate/src/app/gen/)
include_directories(${PROJ_ROOT}/system/swupdate/src/app/gen/ara/ucm/pkgmgr/vdi)
include_directories(${PROJ_ROOT}/system/swupdate/src/app/gen/ara/ucm/pkgmgr/)
include_directories(${PROJ_ROOT}/system/swupdate/src/app/gen/ara/ucm/vpkgmgr/)
include_directories(${CMAKE_CURRENT_SOURCE_DIR}/Common/)


#set(COMPONENT_LIST VpkgFunctionManager UcmmProvider VdaProvider VsmProvider UcmRequester)
set(COMPONENT_LIST VpkgFunctionManager)

foreach (COMPONENT ${COMPONENT_LIST})
    include_directories(Components/${COMPONENT}/inc/)
endforeach ()

foreach (COMPONENT ${COMPONENT_LIST})
    message(STATUS Components/${COMPONENT})
    add_subdirectory(Components/${COMPONENT})
endforeach ()

#add_subdirectory(Executable)
