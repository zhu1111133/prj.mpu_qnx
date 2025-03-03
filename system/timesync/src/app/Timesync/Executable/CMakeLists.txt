# *************************************************************************
# *                                                                       *
# *                      ROBERT BOSCH GMBH                                *
# *                          STUTTGART                                    *
# *                                                                       *
# *          Alle Rechte vorbehalten - All rights reserved                *
# *                                                                       *
# *************************************************************************
set(SOFTWARE_COMPONENT_NAME "Exe_Timesync")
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
        "${CMAKE_CURRENT_SOURCE_DIR}/inc/version.h.in"
        "${PROJECT_BINARY_DIR}/inc/version.h" @ONLY
)

################################################################################
## Create the timesync  executable
################################################################################

aux_source_directory(src SRC_LIST)

add_executable(${TARGET_NAME} ${SRC_LIST})

target_include_directories(${TARGET_NAME}
    PRIVATE
    ${PROJECT_BINARY_DIR}/inc/
    ${CMAKE_BINARY_DIR}/gen/
    ${CMAKE_CURRENT_SOURCE_DIR}/inc/
    )

target_compile_options(${TARGET_NAME} PUBLIC -Wall -Wextra)

message(STATUS ${COMPONENT_LIST})
add_dependencies(${TARGET_NAME} ${COMPONENT_LIST} )

target_link_libraries(${TARGET_NAME} PRIVATE ${COMPONENT_LIST})

target_compile_definitions(${TARGET_NAME} PRIVATE ${COMPILE_DEFINITIONS})
message(STATUS "COMPILE_OPTIONS_DEFAULT=${COMPILE_OPTIONS_DEFAULT}")
target_compile_options(${TARGET_NAME} PRIVATE ${COMPILE_OPTIONS_DEFAULT})

########   FINDING NEEDED PACKAGES BELOW  #######

link_and_include_autosar(${TARGET_NAME})
# link_and_include_utility(${TARGET_NAME})


########   FINDING NEEDED PACKAGES ABOVE  #######

if(("${CMAKE_SYSTEM_NAME}" MATCHES "QNX"))
    target_link_libraries(${TARGET_NAME}
            PRIVATE
            c socket
    )
else()
    target_link_libraries(${TARGET_NAME}
            PRIVATE
            pthread
    )
endif()


install(TARGETS ${TARGET_NAME} ARCHIVE DESTINATION ${INSTALL_PATH_LIB})

#install the binary
if (NOT ENABLE_BUILD_IN_PROJ)
    vrteb_strip_debug(TARGET_NAME ${TARGET_NAME} INSTALL_STRIPPED_DIR /${INSTALL_PATH}/opt/app/timesync/bin/)
endif (NOT ENABLE_BUILD_IN_PROJ)

