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


add_library(${SOFTWARE_COMPONENT_NAME} STATIC)

set_target_properties(${SOFTWARE_COMPONENT_NAME} PROPERTIES POSITION_INDEPENDENT_CODE on)

file(GLOB COMPONENT_SRC_LIST ./src/*.cpp ./inc/*.hpp ./inc/*.h)

message(STATUS "COMPONENT_SRC_LIST= ${COMPONENT_SRC_LIST}" )
target_sources(${SOFTWARE_COMPONENT_NAME}
        PRIVATE
        ${POCO_LIB_LIST}
        ${COMPONENT_SRC_LIST}
        )

########   FINDING NEEDED PACKAGES BELOW  #######


include(${PROJ_ROOT}/cmake/Poco-Config.cmake)
target_include_directories(${SOFTWARE_COMPONENT_NAME}
        PRIVATE
        ${POCO_INC_PATH}
        )
########   FINDING NEEDED PACKAGES ABOVE  #######
target_include_directories(${SOFTWARE_COMPONENT_NAME}
        PUBLIC
        ${CMAKE_CURRENT_LIST_DIR}/inc
        )


include(${PROJ_ROOT}/cmake/Utility.cmake)

message(STATUS ">>>>>>>>>>>>>>>>>>>>>>> Component End ${SOFTWARE_COMPONENT_NAME} <<<<<<<<<<<<<<<<<<<<<<<<<<")
