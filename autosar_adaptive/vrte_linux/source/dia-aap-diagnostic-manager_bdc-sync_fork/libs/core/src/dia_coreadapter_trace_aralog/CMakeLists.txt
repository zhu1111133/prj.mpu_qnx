# \copyright  (c) 2019 Robert Bosch GmbH. All rights reserved.
#

# The version number. Name of the project
project (dia_coreadapter_trace_aralog VERSION 0.1.0)

###################################################################################################
# add some default settings
###################################################################################################
include (${PROJECT_SOURCE_DIR}/../CMakeModules/default.cmake)
include (${PROJECT_SOURCE_DIR}/../CMakeModules/doxygen.cmake)

###################################################################################################
# Header Files
###################################################################################################
set (SOURCE_H
   dia_CoreAdapter_Trace_AraLog.h
   dia_AdapterLoggerAraLog.h
)

###################################################################################################
#  Source Files
###################################################################################################
set (SOURCE_CPP
   dia_CoreAdapter_Trace_AraLog.cpp
   dia_AdapterLoggerAraLog.cpp
)

###################################################################################################
#  Set library name
###################################################################################################
SET ( BuildName "${PROJECT_NAME}" )
###################################################################################################

SET (${PROJECT_NAME}_NAME ${BuildName}
   CACHE INTERNAL "${PROJECT_NAME}: NAME" FORCE)
SET (${PROJECT_NAME}_LIBRARIES ${BuildName}
   CACHE INTERNAL "${PROJECT_NAME}: Libraries" FORCE)
SET (${PROJECT_NAME}_INCLUDE_DIRS ${PROJECT_SOURCE_DIR}
   CACHE INTERNAL "${PROJECT_NAME}: Include Directories" FORCE)

find_package(log-framework-if CONFIG REQUIRED)

###################################################################################################
##
## Building Library
##
###################################################################################################

add_library (${BuildName} SHARED ${SOURCE_CPP} ${SOURCE_H})

# Check if CMAKE file of dependencies is loaded

IF ("${dia_ukernel_NAME}" STREQUAL "")
  MESSAGE (FATAL_ERROR " Variable dia_ukernel_NAME is not set!")
ENDIF ()

target_link_libraries (${BuildName} ${dia_ukernel_LIBRARIES} ${DEV_AAP_ARA_LOG_AR_20_11_LIBRARIES} )

set_target_properties (${BuildName} PROPERTIES PUBLIC_HEADER "${SOURCE_H}")

install (TARGETS ${BuildName}
    LIBRARY DESTINATION         ${LIBRARY_DIR_INSTALL}
    ARCHIVE DESTINATION         ${ARCHIVE_DIR_INSTALL}
    PUBLIC_HEADER DESTINATION   ${HEADER_DIR_INSTALL}
)

## Add Dependencies
add_dependencies (${BuildName} ${dia_ukernel_NAME})

message(STATUS "Dependencies: 1. " ${dia_ukernel_NAME})
message(STATUS "Dependencies: 2. " ${DEV_AAP_ARA_LOG_AR_20_11_LIBRARIES})

## Add Target Includes
target_include_directories (${BuildName} PRIVATE ${PROJECT_SOURCE_DIR})
target_include_directories (${BuildName} PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})

target_include_directories (${BuildName} PRIVATE ${dia_ukernel_INCLUDE_DIRS})
target_include_directories (${BuildName} PRIVATE ${DEV_AAP_ARA_LOG_AR_20_11_INCLUDE_DIRS})

##
## UnitTest
##

IF (BUILD_TESTING)
    SET (BuildName "${BuildName}${CUSTOM_UNITTEST_LIBS_POSTFIX}")

    add_library ( ${BuildName} SHARED ${SOURCE_CPP} ${SOURCE_H} )

    ## Check if CMAKE file of dependencies is loaded
    IF ("${dia_ukernel_NAME}" STREQUAL "")
        message (FATAL_ERROR " Variable dia_ukernel_NAME is not set!")
    ENDIF ()

    target_link_libraries ( ${BuildName} ${dia_ukernel_LIBRARIES}${CUSTOM_UNITTEST_LIBS_POSTFIX} )
    install (TARGETS ${BuildName}
        LIBRARY DESTINATION         ${LIBRARY_DIR_INSTALL}
        ARCHIVE DESTINATION         ${ARCHIVE_DIR_INSTALL}
        PUBLIC_HEADER DESTINATION   ${HEADER_DIR_INSTALL}
    )

    ## Add Dependencies
    add_dependencies (${BuildName} ${dia_ukernel_NAME}${CUSTOM_UNITTEST_LIBS_POSTFIX} )

    message (STATUS "Dependencies: 1. " ${dia_ukernel_NAME}${CUSTOM_UNITTEST_LIBS_POSTFIX})

    ## Add Target Includes
    target_include_directories (${BuildName} PRIVATE ${PROJECT_SOURCE_DIR})
    target_include_directories (${BuildName} PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})
    target_include_directories (${BuildName} PRIVATE ${PROJECT_SOURCE_DIR}/../dia_ukernel/)

    target_compile_definitions(${BuildName} PRIVATE -D__DIA_UNIT_TESTING__)

ENDIF ()

###################################################################################################
## TODO: Fix me ... since we are copy all headers!
###################################################################################################
# file (GLOB MY_PUBLIC_HEADERS "${PROJECT_SOURCE_DIR}/*.h")
# file (COPY ${MY_PUBLIC_HEADERS} DESTINATION ${PROJECT_SOURCE_DIR}/../../inc/)