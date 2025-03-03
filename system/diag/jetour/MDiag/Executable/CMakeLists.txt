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

set(EXE_APP_NAME "Exe_MDiag")
set(PROJECT_NAME ${EXE_APP_NAME})
project(${PROJECT_NAME} LANGUAGES CXX)

add_executable(${PROJECT_NAME} src/${EXE_APP_NAME}.cpp)

###### Find & link needed packages below ######
if(VRTE_R2408_ENABLED)
set(diag_tools ${CMAKE_CURRENT_SOURCE_DIR}/../../../platform/Tools/DiagTester/Qnx/DiagTester)
set(diag_tools_cfg ${CMAKE_CURRENT_SOURCE_DIR}/../../Common/config/DiagTester.config)
else()
set(diag_config_files ${CMAKE_CURRENT_SOURCE_DIR}/../../Common/config/dm_config.bin)
set(diag_tools ${CMAKE_CURRENT_SOURCE_DIR}/../../../platform/Tools/DiagTester/Linux/DiagTester)
set(diag_tools_cfg ${CMAKE_CURRENT_SOURCE_DIR}/../../Common/config/DiagTester.config)
endif()

# ARA::COM
find_package(com-communication-manager CONFIG REQUIRED)

# ARA::LOG
find_package(log-framework-if CONFIG REQUIRED)

# ARA::EXEC
find_package(exm-executionclient-lib CONFIG REQUIRED)

target_link_libraries(${PROJECT_NAME}
    PRIVATE
        ${COM_COMMUNICATION_MANAGER_LIBRARIES}
        ${EXM_EXECUTIONCLIENT_LIB_LIBRARIES}
        Dispatcher
        rbDiag
        secDiag
        custDiag
        rbCommon
)

target_include_directories(${PROJECT_NAME}
    PRIVATE
    	${COM_COMMUNICATION_MANAGER_INCLUDE_DIRS}
    	${LOG_FRAMEWORK_IF_INCLUDE_DIRS}
        # ${CMAKE_CURRENT_LIST_DIR}/../Components/Dispacther/inc
)



#install the binary
vrteb_strip_debug(TARGET_NAME ${PROJECT_NAME} INSTALL_STRIPPED_DIR /${INSTALL_PATH}/opt/app/diag/bin)
if(VRTE_R2408_ENABLED)
install(FILES ${diag_tools} DESTINATION /${INSTALL_PATH}/opt/app/diag/bin
        PERMISSIONS OWNER_EXECUTE OWNER_WRITE OWNER_READ)
install(FILES ${diag_tools_cfg} DESTINATION /${INSTALL_PATH}/opt/app/diag/etc)
else()
install(FILES ${diag_config_files} DESTINATION /${INSTALL_PATH}/opt/vrte/dia-diagnostic-manager/etc)
install(FILES ${diag_tools} DESTINATION /${INSTALL_PATH}/opt/app/diag/bin
        PERMISSIONS OWNER_EXECUTE OWNER_WRITE OWNER_READ)
install(FILES ${diag_tools_cfg} DESTINATION /${INSTALL_PATH}/opt/app/diag/etc)
endif()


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