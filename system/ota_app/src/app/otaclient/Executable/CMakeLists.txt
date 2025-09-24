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

cmake_minimum_required(VERSION 3.13)
set(EXE_APP_NAME "Exe_OTAClient")
set(PROJECT_NAME ${EXE_APP_NAME})
project(${PROJECT_NAME} LANGUAGES CXX)

find_package(exm-executionclient-lib REQUIRED)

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

add_executable(${PROJECT_NAME} 
    ${COMPONENT_SRC_LIST}
)

target_link_libraries(${TARGET_NAME} PRIVATE ${COMPONENT_LIST})

########   FINDING NEEDED PACKAGES BELOW  #######

link_and_include_autosar(${TARGET_NAME})
link_and_include_poco(${TARGET_NAME})
link_and_include_utility(${TARGET_NAME})

########   FINDING NEEDED PACKAGES ABOVE  #######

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

#install the binary
install(TARGETS ${PROJECT_NAME} 
    DESTINATION /${INSTALL_PATH}/opt/app/ota_app/ota_client/bin
    COMPONENT ${PROJECT_NAME}  
    PERMISSIONS OWNER_READ OWNER_WRITE OWNER_EXECUTE
)