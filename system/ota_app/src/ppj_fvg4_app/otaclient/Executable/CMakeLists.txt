# *************************************************************************
# *                                                                       *
# *                      ROBERT BOSCH GMBH                                *
# *                          STUTTGART                                    *
# *                                                                       *
# *          Alle Rechte vorbehalten - All rights reserved                *
# *                                                                       *
# *************************************************************************
set(SOFTWARE_COMPONENT_NAME "Exe_OTAClient")
message(STATUS ">>>>>>>>>>>>>>>>>>>>>>> Component Start ${SOFTWARE_COMPONENT_NAME} <<<<<<<<<<<<<<<<<<<<<<<<<<")
set(HB_IPCFHAL_JSON_CONFIG ${CMAKE_CURRENT_SOURCE_DIR}/src/ota_ipcfhal_config.json)
################################################################################
## Extract Git SHA
################################################################################
IF (EXISTS ${PROJ_ROOT}/../../.git)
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
ENDIF (EXISTS ${PROJ_ROOT}/../../.git)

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

add_executable(${TARGET_NAME} ${COMPONENT_SRC_LIST})
target_compile_options(${TARGET_NAME} PUBLIC -Wall -Wextra)

message(STATUS ${COMPONENT_LIST})
add_dependencies(${TARGET_NAME} ${COMPONENT_LIST} )

target_link_libraries(${TARGET_NAME} PRIVATE ${COMPONENT_LIST})

target_compile_definitions(${TARGET_NAME} PRIVATE ${COMPILE_DEFINITIONS})
message(STATUS "COMPILE_OPTIONS_DEFAULT=${COMPILE_OPTIONS_DEFAULT}")
target_compile_options(${TARGET_NAME} PRIVATE ${COMPILE_OPTIONS_DEFAULT})

########   FINDING NEEDED PACKAGES BELOW  #######

link_and_include_autosar(${TARGET_NAME})
link_and_include_poco(${TARGET_NAME})
link_and_include_utility(${TARGET_NAME})
link_and_include_horizon(${SOFTWARE_COMPONENT_NAME})

target_include_directories(${TARGET_NAME} PRIVATE "${CMAKE_BINARY_DIR}/gen/")


########   FINDING NEEDED PACKAGES ABOVE  #######

if (ENABLE_QNX)
    target_link_libraries(${TARGET_NAME}
            PRIVATE
            c socket
            ssl
            crypto
            #hsm-prov
            #hsm_crypto
            #hsm_engine
    )
else(ENABLE_QNX)
    target_link_libraries(${TARGET_NAME}
            PRIVATE
            pthread
    )
endif(ENABLE_QNX)


install(TARGETS ${TARGET_NAME} ARCHIVE DESTINATION ${INSTALL_PATH_LIB})

#install the binary
if (NOT ENABLE_BUILD_IN_PROJ)
    vrteb_strip_debug(TARGET_NAME ${TARGET_NAME} INSTALL_STRIPPED_DIR /${INSTALL_PATH}/opt/app/ota_app/ota_client/bin/)
endif (NOT ENABLE_BUILD_IN_PROJ)
install(FILES ${HB_IPCFHAL_JSON_CONFIG} DESTINATION /${INSTALL_PATH}/opt/app/ota_app/ota_client/etc)
