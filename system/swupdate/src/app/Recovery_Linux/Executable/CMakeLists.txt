# *************************************************************************
# *                                                                       *
# *                      ROBERT BOSCH GMBH                                *
# *                          STUTTGART                                    *
# *                                                                       *
# *          Alle Rechte vorbehalten - All rights reserved                *
# *                                                                       *
# *************************************************************************
set(SOFTWARE_COMPONENT_NAME "Exe_Recovery")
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
set_source_files_properties(${OTA_CLIENT_SRC_LIST} PROPERTIES GENERATED ON)

include(${PROJ_ROOT}/cmake/Poco-Config.cmake)
include(${PROJ_ROOT}/cmake/Utility.cmake)
include(${PROJ_ROOT}/cmake/Security-Config.cmake)
#include(${PROJ_ROOT}/cmake/Nvidia-Config.cmake)


include_directories(${PROJECT_BINARY_DIR}/inc/)
include_directories(${CMAKE_CURRENT_SOURCE_DIR}/inc/)
include_directories(${PROJ_ROOT}/src/lib/include/)
include_directories(${POCO_INC_PATH})
include_directories(${SEC_INC_PATH})
include_directories(${NV_INC_PATH})

add_executable(${TARGET_NAME} ${COMPONENT_SRC_LIST} ${LIB_SRC_LIST})
#target_compile_options(${TARGET_NAME} PUBLIC -Wall -Wextra -Werror)

message(STATUS ${COMPONENT_LIST})
# add_dependencies(${TARGET_NAME} ${COMPONENT_LIST})



# target_compile_definitions(${TARGET_NAME} PRIVATE ${COMPILE_DEFINITIONS})
# message(STATUS "COMPILE_OPTIONS_DEFAULT=${COMPILE_OPTIONS_DEFAULT}")
# target_compile_options(${TARGET_NAME} PRIVATE ${COMPILE_OPTIONS_DEFAULT})

message(STATUS "===>POCO_LIB_PATH=${POCO_LIB_PATH}")
message(STATUS "===>POCO_LIB_LIST=${POCO_LIB_LIST}")
message(STATUS "===>LIBRARY_OUTPUT_PATH=${LIBRARY_OUTPUT_PATH}")
message(STATUS "===>SEC_LIB_LIST=${SEC_LIB_LIST}")

target_link_libraries(${TARGET_NAME}
        PUBLIC
        -Wl,--start-group
        ${POCO_LIB_LIST}
        ${DOIP_LIB_LIST}
        ${COMPONENT_LIST}
        ${SEC_LIB_LIST}
        ${NV_LIB_LIST}
        -Wl,--end-group
        )

if (ENABLE_QNX)
    target_link_libraries(${TARGET_NAME}
            PRIVATE
            c socket
    )
else(ENABLE_QNX)
    target_link_libraries(${TARGET_NAME}
            PRIVATE
            pthread
    )
endif(ENABLE_QNX)
    

# TODO: update following install path
install(TARGETS ${TARGET_NAME} DESTINATION ${EXECUTABLE_OUTPUT_PATH}/bin)
install(TARGETS ${TARGET_NAME} DESTINATION ${C_CHAIN_OUTPUT_DIR}/bin/)
install(DIRECTORY  "${CMAKE_CURRENT_SOURCE_DIR}/etc/www" DESTINATION ${C_CHAIN_OUTPUT_DIR}/bin/)




