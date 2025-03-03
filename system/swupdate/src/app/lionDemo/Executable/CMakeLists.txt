# *************************************************************************
# *                                                                       *
# *                      ROBERT BOSCH GMBH                                *
# *                          STUTTGART                                    *
# *                                                                       *
# *          Alle Rechte vorbehalten - All rights reserved                *
# *                                                                       *
# *************************************************************************
set(SOFTWARE_COMPONENT_NAME "Exe_LiteApp_Demo")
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

#list(REMOVE_DUPLICATES OTA_CLIENT_SRC_LIST)
# set_source_files_properties(${OTA_CLIENT_SRC_LIST} PROPERTIES GENERATED ON)

include_directories(${PROJECT_BINARY_DIR}/inc/)
include_directories(${CMAKE_CURRENT_SOURCE_DIR}/inc/)

add_executable(${TARGET_NAME} ${COMPONENT_SRC_LIST})
target_compile_options(${TARGET_NAME} PUBLIC -Wall -Wextra)

message(STATUS ${COMPONENT_LIST})
add_dependencies(${TARGET_NAME} ${COMPONENT_LIST} )

target_link_libraries(${TARGET_NAME} PRIVATE ${COMPONENT_LIST})

target_compile_definitions(${TARGET_NAME} PRIVATE ${COMPILE_DEFINITIONS})
message(STATUS "COMPILE_OPTIONS_DEFAULT=${COMPILE_OPTIONS_DEFAULT}")
target_compile_options(${TARGET_NAME} PRIVATE ${COMPILE_OPTIONS_DEFAULT})

########   FINDING NEEDED PACKAGES BELOW  #######

link_and_include_poco(${TARGET_NAME})
link_and_include_utility_without_autosar(${TARGET_NAME})


########   FINDING NEEDED PACKAGES ABOVE  #######

if (ENABLE_QNX)
    target_link_libraries(${TARGET_NAME}
            PRIVATE
            c socket
            )
else (ENABLE_QNX)
    target_link_libraries(${TARGET_NAME}
    PRIVATE
    pthread
    )
endif(ENABLE_QNX)

add_custom_command(
    TARGET ${TARGET_NAME} POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
        ${CMAKE_CURRENT_SOURCE_DIR}/src/Exe_LiteApp_Demo.py
        ${CMAKE_BINARY_DIR}/bin/Exe_LiteApp_Demo.py
    COMMENT "Copying src/Exe_LiteApp_Demo.py to ${BIN_DIR}/Exe_LiteApp_Demo.py"
)

install(TARGETS ${TARGET_NAME} ARCHIVE DESTINATION ${INSTALL_PATH_LIB})

if (NOT ENABLE_BUILD_IN_PROJ)
    # install binary
    install(TARGETS ${TARGET_NAME}
            DESTINATION "/${INSTALL_PATH}/opt/app/swupdate"
            )

    # install py
    install(PROGRAMS ${CMAKE_CURRENT_SOURCE_DIR}/src/Exe_LiteApp_Demo.py
            DESTINATION "/${INSTALL_PATH}/opt/app/swupdate"
            )
endif (NOT ENABLE_BUILD_IN_PROJ)
