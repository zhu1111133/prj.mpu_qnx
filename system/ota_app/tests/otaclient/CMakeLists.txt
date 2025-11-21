# *************************************************************************
# *                                                                       *
# *                      ROBERT BOSCH GMBH                                *
# *                          STUTTGART                                    *
# *                                                                       *
# *          Alle Rechte vorbehalten - All rights reserved                *
# *                                                                       *
# *************************************************************************

set(SOFTWARE_COMPONENT_NAME "otaclient_UT")

# --- Include Directories ---
include_directories(${POCO_INC_PATH})
#/home/xbe3szh/Desktop/test/UT_SWupdate/src/app/Ucmm/Components/UcmRequester/inc/ucmrequester.hpp
#/home/xbe3szh/Desktop/test/UT_SWupdate/src/app/Ucm/Common/componentParameterRef.hpp

include_directories(${PROJ_ROOT})
include_directories(${PROJ_ROOT}/system/swupdate/src/app/)
include_directories(${PROJ_ROOT}/system/swupdate/src/app/gen/)
include_directories(${PROJ_ROOT}/system/swupdate/src/app/gen/ara/ucm/pkgmgr/vdi)
include_directories(${PROJ_ROOT}/system/swupdate/src/app/gen/ara/ucm/pkgmgr/)
include_directories(${PROJ_ROOT}/system/swupdate/src/app/gen/ara/ucm/vpkgmgr/)


#/home/xbe3szh/Desktop/test/UT_SWupdate/src/app/Ucm/Common
include_directories(${PROJ_ROOT}/system/swupdate/src/app/Ucm/Common/)
#/home/xbe3szh/Desktop/test/UT_SWupdate/src/app/Ucm/Components/UcmProvider
include_directories(${PROJ_ROOT}/system/swupdate/src/app/Ucm/Components/UcmProvider/inc/)
#/home/xbe3szh/Desktop/test/UT_SWupdate/src/app/Ucm/Components/PkgFunctionManager
include_directories(${PROJ_ROOT}/system/swupdate/src/app/Ucm/Components/PkgFunctionManager/inc)
#include_directories(${PROJ_ROOT}/src/app/Ucm/Components/)

#/home/xbe3szh/Desktop/test/UT_SWupdate/src/app/Ucmm/Common/componentParameterRef.hpp
#/home/xbe3szh/Desktop/test/UT_SWupdate/src/app/Ucmm/Components/UcmRequester/inc/proxymanager.hpp
#/home/xbe3szh/Desktop/test/UT_SWupdate/src/app/Ucmm/Common
include_directories(${PROJ_ROOT}/system/swupdate/src/app/Ucmm/Common/)

#/home/xbe3szh/Desktop/test/UT_SWupdate/src/app/Ucmm/Components/UcmmProvider
include_directories(${PROJ_ROOT}/system/swupdate/src/app/Ucmm/Components/UcmmProvider/inc/)
#/home/xbe3szh/Desktop/test/UT_SWupdate/src/app/Ucmm/Components/UcmRequester
include_directories(${PROJ_ROOT}/system/swupdate/src/app/Ucmm/Components/UcmRequester/inc/)
#/home/xbe3szh/Desktop/test/UT_SWupdate/src/app/Ucmm/Components/VpkgFunctionManager
include_directories(${PROJ_ROOT}/system/swupdate/src/app/Ucmm/Components/VpkgFunctionManager/inc/)

include_directories(${PROJ_ROOT}/system/swupdate/src/app/otaclient/Common/)
include_directories(${PROJ_ROOT}/system/swupdate/src/app/otaclient/Components/UcmmRequester/inc/)
include_directories(${PROJ_ROOT}/system/swupdate/src/app/otaclient/Components/FunctionManager/inc/)

include_directories(${PROJ_ROOT}/autosar_adaptive/vrte_linux/prebuilds/x86_64/sdk/include/)
include_directories(${PROJ_ROOT}/autosar_adaptive/vrte_linux/prebuilds/x86_64/sdk/include/com)
#/home/xbe3szh/Desktop/test/UT_SWupdate/SWUP_UT/Ucmm/mocks/eventbus.hpp
#include_directories(${PROJ_ROOT}/SWUP_UT/Ucmm/mocks)
#/home/xbe3szh/Desktop/test/UT_SWupdate/autosar_adaptive/vrte_linux/prebuilds/x86_64/sdk/include
# --- Mocks ---
#/home/xbe3szh/Desktop/MPC4_QNX/apu/prj.mpu_qnx/system/swupdate/test/SWUP_UT/mocks
set(MOCK_PATH ${PROJ_ROOT}/system/swupdate/test/SWUP_UT/mocks)
include_directories(${MOCK_PATH})
#include_directories(${MOCK_PATH}/requesterprovider/)
#/home/xbe3szh/Desktop/test/UT_SWupdate/SWUP_UT/Ucmm/mocks/requesterprovider/requesterprovider.hpp


message(STATUS "gmock swupdate dir: ${MOCK_PATH}")

set(MOCK_SRC_LIST "")
set(MOCK_SUB_DIR_LIST "com" "core" "log" "per")
foreach (SUB_DIR ${MOCK_SUB_DIR_LIST})
    aux_source_directory(${MOCK_PATH}/ara/${SUB_DIR} MOCK_SRC_LIST)
endforeach ()
aux_source_directory(${MOCK_PATH}/com/utils/ MOCK_SRC_LIST)
#/home/xbe3szh/Desktop/test/UT_SWupdate/src/app/gen/ara/ucm
aux_source_directory(${PROJ_ROOT}/system/swupdate/src/app/gen/ara/ucm/vpkgmgr MOCK_SRC_LIST)
aux_source_directory(${PROJ_ROOT}/system/swupdate/src/app/gen/ara/ucm/pkgmgr MOCK_SRC_LIST)
aux_source_directory(${PROJ_ROOT}/system/swupdate/src/app/gen/ara/ucm/pkgmgr/vdi MOCK_SRC_LIST)
#aux_source_directory(${PROJ_ROOT}/src/app/gen/ MOCK_SRC_LIST)
#aux_source_directory(${PROJ_ROOT}/src/app/Ucmm/Components/UcmRequester/src MOCK_SRC_LIST)
#aux_source_directory(${PROJ_ROOT}/src/app/Ucmm/Components/UcmRequester/inc MOCK_SRC_LIST)

#/home/xbe3szh/Desktop/test/UT_SWupdate/src/app/Ucmm/Components/UcmRequester/src

# --- Test Source ---
set(TEST_SRC_LIST
    #FuncCampaign_UT.cpp
    FunctionManager_UT.cpp

)

# --- Define Test Executable ---
STRING(REGEX REPLACE "^\\./|\\.c[a-zA-Z0-9_]*$" "" TEST_EXE_NAME FunctionManager_UT)
message(STATUS "add test tool: ${TEST_EXE_NAME}")
message(STATUS "test src: ${TEST_SRC_LIST}")
message(STATUS "mocks src: ${MOCK_SRC_LIST}")

set(CMAKE_BUILD_RPATH ${PROJ_ROOT}/autosar_adaptive/vrte_linux/prebuilds/x86_64/sdk/lib/)
set(CMAKE_BUILD_RPATH_USE_ORIGIN ON)
link_directories(${PROJ_ROOT}/autosar_adaptive/vrte_linux/prebuilds/x86_64/sdk/lib/)

add_executable(${TEST_EXE_NAME} ${TEST_SRC_LIST} ${MOCK_SRC_LIST})
#add_executable(${TEST_EXE_NAME} ${TEST_SRC_LIST})
# --- Link Libraries ---
message(STATUS "Start Target link")

find_package(GTest REQUIRED)
if (ENABLE_NO_UPDATE_MODE)
    target_compile_definitions(${TEST_EXE_NAME}  PRIVATE ENABLE_NO_UPDATE_MODE)
    message(STATUS "Start Target compile definition link")
endif()

target_link_libraries(${TEST_EXE_NAME} PUBLIC
    #FuncCampaign   
    #FuncManager
    Utility_swupdate
    FunctionManager     
    PkgFunctionManager
    VpkgFunctionManager
    #UcmmRequester 
    #UcmProvider
    #UcmmProvider
    #UcmRequester
    StmRequester
    ${POCO_LIB_LIST}
    GTest::gtest_main
    GTest::gmock_main
    # regex  # 如果不需要，注释掉
    #${PROJ_ROOT}/autosar_adaptive/vrte_linux/prebuilds/x86_64/sdk/lib/librb-json-parser.so
    rb-json-parser
)

# 确保测试能访问所有头文件
target_include_directories(${TEST_EXE_NAME} PUBLIC
    ${POCO_INC_PATH}
    ${MOCK_PATH}
    ${PROJ_ROOT}
    
)

# --- Custom Utility ---
link_and_include_utility(${TEST_EXE_NAME})
message(STATUS "SWUT Cmake done")