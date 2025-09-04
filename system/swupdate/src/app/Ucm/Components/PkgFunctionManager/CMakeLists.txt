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

target_sources(${SOFTWARE_COMPONENT_NAME}
        PRIVATE
        ${POCO_LIB_LIST}
        ${COMPONENT_SRC_LIST}
        )

########   FINDING NEEDED PACKAGES BELOW  #######

if (ENABLE_NO_UPDATE_MODE)
    target_compile_definitions(${SOFTWARE_COMPONENT_NAME}  PRIVATE ENABLE_NO_UPDATE_MODE)
    #message(STATUS "Start Target compile definition link")
endif()

link_and_include_autosar(${SOFTWARE_COMPONENT_NAME})
link_and_include_poco(${SOFTWARE_COMPONENT_NAME})
link_and_include_utility(${SOFTWARE_COMPONENT_NAME})

########   FINDING NEEDED PACKAGES ABOVE  #######

message(STATUS ">>>>>>>>>>>>>>>>>>>>>>> Component End ${SOFTWARE_COMPONENT_NAME} <<<<<<<<<<<<<<<<<<<<<<<<<<")
