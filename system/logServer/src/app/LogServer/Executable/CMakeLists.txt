# *************************************************************************
# *                                                                       *
# *                      ROBERT BOSCH GMBH                                *
# *                          STUTTGART                                    *
# *                                                                       *
# *          Alle Rechte vorbehalten - All rights reserved                *
# *                                                                       *
# *************************************************************************
set(SOFTWARE_COMPONENT_NAME "Exe_LogServer")
message(STATUS ">>>>>>>>>>>>>>>>>>>>>>> Component Start ${SOFTWARE_COMPONENT_NAME} <<<<<<<<<<<<<<<<<<<<<<<<<<")

################################################################################
## Extract Git SHA
################################################################################
IF (EXISTS ${CMAKE_CURRENT_SOURCE_DIR}/.git)
    FIND_PACKAGE(Git)
    IF (GIT_FOUND)
        EXECUTE_PROCESS(
                COMMAND ${GIT_EXECUTABLE} rev-parse HEAD
                WORKING_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}"
                OUTPUT_VARIABLE "GIT_COMMIT_HASH"
                ERROR_QUIET
                OUTPUT_STRIP_TRAILING_WHITESPACE)
        MESSAGE(STATUS "Git version: ${GIT_COMMIT_HASH}")
    ELSE (GIT_FOUND)
        SET(GIT_COMMIT_HASH 0)
        MESSAGE(STATUS "Git version not found, GIT_COMMIT_HASH set to 0")
    ENDIF (GIT_FOUND)
ENDIF (EXISTS ${CMAKE_CURRENT_SOURCE_DIR}/.git)

################################################################################
## Generate the version file
################################################################################
set(TARGET_NAME ${SOFTWARE_COMPONENT_NAME})

configure_file(
        "${CMAKE_CURRENT_SOURCE_DIR}/src/version.h.in"
        "${PROJECT_BINARY_DIR}/inc/version.h" @ONLY
)

################################################################################
## Create the otaclient  executable
################################################################################
file(GLOB COMPONENT_SRC_LIST ./src/*.cpp ./inc/*.hpp ./inc/*.h)

include_directories(${PROJECT_BINARY_DIR}/inc/)
include_directories(${CMAKE_CURRENT_SOURCE_DIR}/inc/)

if("${PLATFORM_VAR}" MATCHES "ORIN")
    include_directories(${CMAKE_CURRENT_SOURCE_DIR}/../../../../../../chipcode/driveos/standard/drive-qnx/auto-safety/ccplex_sf/Fsi-ccplex-com/inc/)
endif()


add_executable(${TARGET_NAME} ${COMPONENT_SRC_LIST})
target_compile_options(${TARGET_NAME} PUBLIC -Wall -Wextra)

message(STATUS ${COMPONENT_LIST})
add_dependencies(${TARGET_NAME} ${COMPONENT_LIST} )



target_link_libraries(${TARGET_NAME} PRIVATE ${COMPONENT_LIST})


if("${PLATFORM_VAR}" MATCHES "ORIN")
    set(NV_FSI_COM_LIB_DIR ${CMAKE_CURRENT_SOURCE_DIR}/../../../../../../chipcode/driveos/safety/drive-qnx-safety/nvidia-bsp/aarch64le/usr/lib/)

    target_link_libraries(${TARGET_NAME}
    PRIVATE
    ${NV_FSI_COM_LIB_DIR}/libnvdvms_client.so
    ${NV_FSI_COM_LIB_DIR}/libNvFsiComLib.so
    ${NV_FSI_COM_LIB_DIR}/libnvivc.so
    ${NV_FSI_COM_LIB_DIR}/libnvdtcommon.so
    ${NV_FSI_COM_LIB_DIR}/libnvrm_mem.so
    ${NV_FSI_COM_LIB_DIR}/libnvsocsys.so
    ${NV_FSI_COM_LIB_DIR}/libnvos.so
    ${NV_FSI_COM_LIB_DIR}/libnvsciipc.so
    )
endif()


target_compile_definitions(${TARGET_NAME} PRIVATE ${COMPILE_DEFINITIONS})
message(STATUS "COMPILE_OPTIONS_DEFAULT=${COMPILE_OPTIONS_DEFAULT}")
target_compile_options(${TARGET_NAME} PRIVATE ${COMPILE_OPTIONS_DEFAULT})

########   FINDING NEEDED PACKAGES BELOW  #######

link_and_include_autosar(${TARGET_NAME})
link_and_include_utility(${TARGET_NAME})


target_include_directories(${TARGET_NAME} PRIVATE "${CMAKE_BINARY_DIR}/gen/")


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
