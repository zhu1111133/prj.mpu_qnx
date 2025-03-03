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
link_and_include_utility(${SOFTWARE_COMPONENT_NAME})
# include_directories(/home/xnl1wx/workspace/orinY_6.5.2.0-maindev/chipcode/driveos/standard/drive-qnx/auto-safety/ccplex_sf/Fsi-ccplex-com/inc/)
include_directories(${CMAKE_CURRENT_SOURCE_DIR}/../../../../../../../chipcode/driveos/standard/drive-qnx/auto-safety/ccplex_sf/Fsi-ccplex-com/inc/)

message(STATUS ">>>>>>>>>>>>>>>>>>>>>>> Component End ${SOFTWARE_COMPONENT_NAME} <<<<<<<<<<<<<<<<<<<<<<<<<<")
