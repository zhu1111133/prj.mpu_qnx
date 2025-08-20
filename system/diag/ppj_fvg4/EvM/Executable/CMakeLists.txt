# *************************************************************************
# *                                                                       *
# *                      ROBERT BOSCH GMBH                                *
# *                          STUTTGART                                    *
# *                                                                       *
# *          Alle Rechte vorbehalten - All rights reserved                *
# *                                                                       *
# *************************************************************************

cmake_minimum_required(VERSION 3.12)
# get_filename_component(PROJ_ROOT "${CMAKE_CURRENT_LIST_DIR}/../" ABSOLUTE)
# message("PROJ_ROOT: ${PROJ_ROOT}")
set(EXE_APP_NAME "Exe_EvM")
set(PROJECT_NAME ${EXE_APP_NAME})
project(${PROJECT_NAME} LANGUAGES CXX)

add_executable(${PROJECT_NAME} src/${EXE_APP_NAME}.cpp)

###### Find & link needed packages below ######
include(vrteb_fs_cli)
# ARA::COM
find_package(com-communication-manager CONFIG REQUIRED)

# ARA::LOG
find_package(log-framework-if CONFIG REQUIRED)

# ARA::EXEC
find_package(exm-executionclient-lib CONFIG REQUIRED)

# ARA::PHM
find_package(ara-phm CONFIG REQUIRED)

file(GLOB_RECURSE ARXML_FILES1
    # Component Specific
    "${RB_CFG_PATH}/j6b_single_machine/executable/EvM/Components/Evm_Phm_Component.arxml")
# Generate PHM header for instance specifier
vrteb_generate_phm(
    OUTDIR ${CMAKE_BINARY_DIR}/gen/EvM/
    PHM_LIB phm_lib_name_EvM
    MANUAL_DEP
    OTHER_TOOL_OPTIONS "-ftl" "${ARA_PHM_FTL_INSTALL_DIR}"
    ARXML ${ARXML_FILES1}
    )

target_link_libraries(${PROJECT_NAME}
    PRIVATE
        phm_lib_name_EvM
        ${ARA_PHM_LIBRARIES}
        ${COM_COMMUNICATION_MANAGER_LIBRARIES}
        ${EXM_EXECUTIONCLIENT_LIB_LIBRARIES}
        evmDispacther
        rbEvM
        rbCommon
)

target_include_directories(${PROJECT_NAME}
    PRIVATE
    	${COM_COMMUNICATION_MANAGER_INCLUDE_DIRS}
    	${LOG_FRAMEWORK_IF_INCLUDE_DIRS}
        ${CMAKE_CURRENT_LIST_DIR}/inc
        ${CMAKE_CURRENT_LIST_DIR}/../../../platform/EvM/Components/Dispacther/inc
        ${CMAKE_CURRENT_LIST_DIR}/../../../platform/EvM/Components/evmDebounce/inc
        ${CMAKE_CURRENT_LIST_DIR}/../../../platform/Common/rbCommon/inc
		${CMAKE_BINARY_DIR}/gen/rbCommon
        ${CMAKE_BINARY_DIR}/gen/EvM
        ${CMAKE_BINARY_DIR}/gen/rbEvM
)

#install the binary
vrteb_strip_debug(TARGET_NAME ${PROJECT_NAME} INSTALL_STRIPPED_DIR /${INSTALL_PATH}/opt/app/diag/bin)
#################################################################################
#                Utility setting for Cmake file                                 #
#################################################################################
# function to redefine macro __FILE__
function(redefine_file_macro targetname)
    # Get all source files of the current target
    get_target_property(source_files "${targetname}" SOURCES)
    # Traverse source files
    foreach(sourcefile ${source_files})
        # Get compilation parameters of current file
        get_property(defs SOURCE "${sourcefile}"
            PROPERTY COMPILE_DEFINITIONS)
        # Get absolute path
        get_filename_component(filepath "${sourcefile}" ABSOLUTE)
        # Repalce project path to NULL(path will like src/xx.cpp)
        string(REPLACE ${CMAKE_CURRENT_LIST_DIR}/src/ "" relpath ${filepath})
        # Repalce project specific path to NULL(path will be xx.cpp)
        string(REGEX REPLACE "[0-9a-zA-Z_/]+/([0-9a-zA-Z]+).cpp" "\\1.cpp" src_name "${relpath}")
        # Change __FILE__ macro with new value
        list(APPEND defs "__FILE__=\"${src_name}\"")
        # Adjust compilation parameters
        set_property(
            SOURCE "${sourcefile}"
            PROPERTY COMPILE_DEFINITIONS ${defs}
            )
    endforeach()
endfunction()
# Avoid build warning as we will change macro __FILE__
add_definitions(-Wno-builtin-macro-redefined)

redefine_file_macro(${PROJECT_NAME})