# *************************************************************************
# *                                                                       *
# *                      ROBERT BOSCH GMBH                                *
# *                          STUTTGART                                    *
# *                                                                       *
# *          Alle Rechte vorbehalten - All rights reserved                *
# *                                                                       *
# *************************************************************************

string(REGEX REPLACE ".*/\(.*\)" "\\1" CURDIR ${CMAKE_CURRENT_SOURCE_DIR})
set(SOFTWARE_COMPONENT_NAME ${CURDIR})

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
        "../../Executable/src/version.h.in"
        "${PROJECT_BINARY_DIR}/inc/version.h" @ONLY
)

include_directories(${PROJECT_BINARY_DIR}/inc/)

add_library(${SOFTWARE_COMPONENT_NAME} SHARED)


set_target_properties(${SOFTWARE_COMPONENT_NAME} PROPERTIES POSITION_INDEPENDENT_CODE on)

file(GLOB COMPONENT_SRC_LIST ./src/*.cpp  ./src/*.c ./inc/*.hpp ./inc/*.h)

target_sources(${SOFTWARE_COMPONENT_NAME}
        PRIVATE
        ${COMPONENT_SRC_LIST}
        )

########   FINDING NEEDED PACKAGES BELOW  #######

link_and_include_poco(${SOFTWARE_COMPONENT_NAME})
link_and_include_utility_without_autosar(${SOFTWARE_COMPONENT_NAME})

########   FINDING NEEDED PACKAGES ABOVE  #######

install(TARGETS ${SOFTWARE_COMPONENT_NAME} ARCHIVE DESTINATION ${INSTALL_PATH_LIB})

if (NOT ENABLE_BUILD_IN_PROJ)
    # install so    
    install(TARGETS ${TARGET_NAME}
            DESTINATION "/${INSTALL_PATH}/opt/app/swupdate"
            )
endif (NOT ENABLE_BUILD_IN_PROJ)

message(STATUS ">>>>>>>>>>>>>>>>>>>>>>> Component End ${SOFTWARE_COMPONENT_NAME} <<<<<<<<<<<<<<<<<<<<<<<<<<")
