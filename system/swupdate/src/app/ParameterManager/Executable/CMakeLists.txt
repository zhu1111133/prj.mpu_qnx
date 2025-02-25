# *************************************************************************
# *                                                                       *
# *                      ROBERT BOSCH GMBH                                *
# *                          STUTTGART                                    *
# *                                                                       *
# *          Alle Rechte vorbehalten - All rights reserved                *
# *                                                                       *
# *************************************************************************
set(SOFTWARE_COMPONENT_NAME "Exe_ParamManager")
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
## Create the ucm executable
################################################################################
file(GLOB COMPONENT_SRC_LIST ./src/*.cpp ./inc/*.hpp ./inc/*.h)

#list(REMOVE_DUPLICATES OTA_CLIENT_SRC_LIST)
# set_source_files_properties(${OTA_CLIENT_SRC_LIST} PROPERTIES GENERATED ON)

include(${PROJ_ROOT}/cmake/Poco-Config.cmake)
include(${PROJ_ROOT}/cmake/Utility.cmake)


include_directories(${ARACOM_IFGEN}/)
include_directories(${PROJECT_BINARY_DIR}/inc/)
include_directories(${CMAKE_CURRENT_SOURCE_DIR}/inc/)
include_directories(${LOG_FRAMEWORK_IF_INCLUDE_DIRS}/)
include_directories(${PROJ_ROOT}/src/lib/include/)
include_directories(${CORE_TYPES_INCLUDE_DIRS}/)

#include_directories(${TAR_INC_PATH})
message(STATUS POCO_INC_PATH=${POCO_INC_PATH})
include_directories(${POCO_INC_PATH})

add_executable(${TARGET_NAME} ${COMPONENT_SRC_LIST} ${LIB_SRC_LIST})

target_compile_options(${TARGET_NAME} PUBLIC -Wall -Wextra)

message(STATUS ${COMPONENT_LIST})
add_dependencies(${TARGET_NAME} ${COMPONENT_LIST})

target_compile_definitions(${TARGET_NAME} PRIVATE ${COMPILE_DEFINITIONS})
message(STATUS "COMPILE_OPTIONS_DEFAULT=${COMPILE_OPTIONS_DEFAULT}")
target_compile_options(${TARGET_NAME} PRIVATE ${COMPILE_OPTIONS_DEFAULT})

message(STATUS POCO_LIB_LIST=${POCO_LIB_LIST})


target_link_libraries(${TARGET_NAME}
        PRIVATE
        ${COMPONENT_LIST}
        ${POCO_LIB_LIST}
        ${com-communication-manager_LIBRARIES}
        ${PER_LIB_LIBRARY}
        ${EXM_EXECUTIONCLIENT_LIB_LIBRARIES}
        c socket
        )

target_include_directories(${TARGET_NAME}
        PRIVATE
        ${com-communication-manager_INCLUDE_DIRS}
        ${exm-executionclient_INCLUDE_DIRS}
        ${ARACOM_IFGEN}
        )

install(TARGETS ${TARGET_NAME} ARCHIVE DESTINATION ${INSTALL_PATH_LIB})

#install the binary
if (DEFINED WAVE3_VARIANT)
    if (${WAVE3_VARIANT} STREQUAL "WAVE3.3_P")
        vrteb_strip_debug(TARGET_NAME ${TARGET_NAME} INSTALL_STRIPPED_DIR /${WAVE3.3_PRIMARY_PATH}/opt/app/parammanager/bin/)
    elseif (${WAVE3_VARIANT} STREQUAL "WAVE3.3_S")
        vrteb_strip_debug(TARGET_NAME ${TARGET_NAME} INSTALL_STRIPPED_DIR /${WAVE3.3_SECONDARY_PATH}/opt/app/parammanager/bin/)
    elseif (${WAVE3_VARIANT} STREQUAL "WAVE3.2")
        vrteb_strip_debug(TARGET_NAME ${TARGET_NAME} INSTALL_STRIPPED_DIR /${WAVE3.2_PATH}/opt/app/parammanager/bin/)
    endif ()

endif ()
