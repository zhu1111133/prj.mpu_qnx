# *************************************************************************
# *                                                                       *
# *                      ROBERT BOSCH GMBH                                *
# *                          STUTTGART                                    *
# *                                                                       *
# *          Alle Rechte vorbehalten - All rights reserved                *
# *                                                                       *
# *************************************************************************

################################################################################
## Generate the version file
################################################################################
set(TARGET_NAME "Exe_LogTestClient")
set(SOFTWARE_COMPONENT_NAME "LogManagementServer")
set(CMAKE_VERBOSE_MAKEFILE ON)
message(STATUS ">>>>>>>>>>>>>>>>>>>>>>> Component Start ${TARGET_NAME} <<<<<<<<<<<<<<<<<<<<<<<<<<")
################################################################################
## Create the otaclient  executable
################################################################################
message(STATUS "1 CMAKE_BINARY_DIR: ${CMAKE_BINARY_DIR}")
message(STATUS "1 ARXML_EXECUTABLE_ROOT_PATH: ${ARXML_EXECUTABLE_ROOT_PATH}")
message(STATUS "1 ARXML_INTERFACE_ROOT_PATH: ${ARXML_INTERFACE_ROOT_PATH}")

#file(GLOB CLIENT_SRC_LIST ./*.cpp ./*.hpp ./*.h ${CMAKE_BINARY_DIR}/gen/com/bosch/wave3/logserver/*.cpp 
#${CMAKE_BINARY_DIR}/gen/shadow/mode/log/*.cpp)
file(GLOB CLIENT_SRC_LIST ./*.cpp ./*.hpp ./*.h)

message(STATUS "start add executable")
add_executable(${TARGET_NAME} ${CLIENT_SRC_LIST})
target_compile_options(${TARGET_NAME} PUBLIC -Wall -Wextra)

include_directories(${PROJECT_BINARY_DIR}/inc/)
include_directories(${CMAKE_CURRENT_SOURCE_DIR}/inc/)

########   FINDING NEEDED PACKAGES BELOW  #######

### ARA::COM
find_package(com-communication-manager CONFIG REQUIRED)

### ARA::LOG
find_package(log-framework-if CONFIG REQUIRED)

### ARA::EXEC
find_package(exm-executionclient-lib CONFIG REQUIRED)

### ARA::PER
find_package(per-lib CONFIG REQUIRED)
list(APPEND ARXML_FILES ${ARXML_INTERFACE_ROOT_PATH}/logServer_interface.arxml)
list(APPEND ARXML_FILES ${ARXML_EXECUTABLE_ROOT_PATH}/LogServer/Components/logserver_mgr.arxml)
list(APPEND ARXML_FILES ${ARXML_INTERFACE_ROOT_PATH}/shadow_mode_log.arxml)
list(APPEND ARXML_FILES ${ARXML_EXECUTABLE_ROOT_PATH}/LogServer/Components/logserver_shadow.arxml)

#generate_cpp_from_arxml_proxy(
#       VERBOSE
#       SOFTWARE_COMPONENT_NAME ${TARGET_NAME}
#       SERVICE shadow.mode.log.shadowmodelogtransfer
#       SERVICE com.bosch.wave3.logserver.logserverinterface
#       ARXML ${ARXML_FILES}
#)
include(vrteb_fs_cli)
# Generate C++ proxy via vrteb module
vrteb_generate_comapi(
        VERBOSE
        SERVICE shadow.mode.log.shadowmodelogtransfer
        SERVICE com.bosch.wave3.logserver.logserverinterface
        OUTDIR ${CMAKE_BINARY_DIR}/gen/
        PROXY_LIB ${TARGET_NAME}_proxy_lib
        ARXML ${ARXML_FILES}
)
target_link_libraries(${TARGET_NAME} 
    PRIVATE 
        ${com-communication-manager_LIBRARIES}
        ${log-framework-if_LIBRARIES}
        ${EXM_EXECUTIONCLIENT_LIB_LIBRARIES}
        ${TARGET_NAME}_proxy_lib
)

target_include_directories(${TARGET_NAME}
    PRIVATE
        ${com-communication-manager_INCLUDE_DIRS}
        ${log-framework-if_INCLUDE_DIRS}
        ${CMAKE_BINARY_DIR}/gen/
)


########   FINDING NEEDED PACKAGES ABOVE  #######

if(("${CMAKE_SYSTEM_NAME}" MATCHES "QNX"))
    target_link_libraries(${TARGET_NAME}
            PRIVATE
            c socket
    )
endif()

install(TARGETS ${TARGET_NAME} ARCHIVE DESTINATION ${INSTALL_PATH_LIB})

#install the binary
if (NOT ENABLE_BUILD_IN_PROJ)
    vrteb_strip_debug(TARGET_NAME ${TARGET_NAME} INSTALL_STRIPPED_DIR ${INSTALL_PATH_ROOT}opt/app/logServer/bin/)
endif (NOT ENABLE_BUILD_IN_PROJ)
