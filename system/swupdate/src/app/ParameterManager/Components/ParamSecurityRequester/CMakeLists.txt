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
set(ARACOM_IFGEN "${CMAKE_BINARY_DIR}/gen/${SOFTWARE_COMPONENT_NAME}")


add_library(${SOFTWARE_COMPONENT_NAME} STATIC)
set_target_properties(${SOFTWARE_COMPONENT_NAME} PROPERTIES POSITION_INDEPENDENT_CODE on)

file(GLOB COMPONENT_SRC_LIST ./src/*.cpp ./inc/*.hpp ./inc/*.h ./inc/ara/*.h)

target_sources(${SOFTWARE_COMPONENT_NAME}
        PRIVATE
        ${COMPONENT_SRC_LIST}
        )

########   FINDING NEEDED PACKAGES BELOW  #######

include(${PROJ_ROOT}/cmake/AutoSar-Config.cmake)
link_and_include_autosar(${SOFTWARE_COMPONENT_NAME} ${TARGET_PLATFORMS_OS})

target_link_libraries(${SOFTWARE_COMPONENT_NAME}
        PRIVATE
        ${AP_LIB_LIST}
        )

target_include_directories(${SOFTWARE_COMPONENT_NAME}
        PRIVATE
        ${com-communication-manager_INCLUDE_DIRS}
        ${LOG_FRAMEWORK_IF_INCLUDE_DIRS}
        ${ARACOM_IFGEN}
        )

include(${PROJ_ROOT}/cmake/Poco-Config.cmake)
target_include_directories(${SOFTWARE_COMPONENT_NAME}
        PRIVATE
        ${POCO_INC_PATH}
        )

########   FINDING NEEDED PACKAGES ABOVE  #######
target_include_directories(${SOFTWARE_COMPONENT_NAME}
        PUBLIC
        ${CMAKE_CURRENT_LIST_DIR}/inc
        ${CMAKE_BINARY_DIR}/gen/${SOFTWARE_COMPONENT_NAME}
        )

########   generate C++ src files from ARXML files  ########

# Provide the software components as a static library. These also build the proxy skeletons.
#list(APPEND ARXML_FILES ${ARXML_INTERFACE_ROOT_PATH}/system_info_interface.arxml)
#list(APPEND ARXML_FILES ${ARXML_EXECUTABLE_ROOT_PATH}/otaclient/Components/Variant_Component.arxml)

list(APPEND ARXML_FILES ${ARXML_INTERFACE_ROOT_PATH}/SecManager_interface.arxml)
list(APPEND ARXML_FILES ${ARXML_EXECUTABLE_ROOT_PATH}/otaclient/Components/Sec_Component.arxml)

### generate C++ src files from ARXML files
include(vrteb_fs_cli)

# trigger generation of skeletons via vrteb module

vrteb_generate_comapi(
        VERBOSE
        SERVICE
        com.bosch.wave3.sec_manager.secmanagerinterface

        OUTDIR ${CMAKE_BINARY_DIR}/gen/${SOFTWARE_COMPONENT_NAME}
        PROXY_LIB ${SOFTWARE_COMPONENT_NAME}_proxy_lib
        SKELETON_LIB ${SOFTWARE_COMPONENT_NAME}_skeleton_lib
        ARXML ${ARXML_FILES}
)
#
#list(APPEND AP_LIB_LIST ${SOFTWARE_COMPONENT_NAME}_proxy_lib)

########   FINDING NEEDED PACKAGES ABOVE  #######
target_link_libraries(${SOFTWARE_COMPONENT_NAME}
        PRIVATE
        ${SOFTWARE_COMPONENT_NAME}_proxy_lib
        ${AP_LIB_LIST}
        )


include(${PROJ_ROOT}/cmake/Utility.cmake)

message(STATUS ">>>>>>>>>>>>>>>>>>>>>>> Component End ${SOFTWARE_COMPONENT_NAME} <<<<<<<<<<<<<<<<<<<<<<<<<<")
