# *************************************************************************
# *                                                                       *
# *                      ROBERT BOSCH GMBH                                *
# *                          STUTTGART                                    *
# *                                                                       *
# *          Alle Rechte vorbehalten - All rights reserved                *
# *                                                                       *
# *************************************************************************

cmake_minimum_required(VERSION 3.16.3 )
project(ProjectName)

string(REGEX REPLACE ".*/\(.*\)" "\\1" CURDIR ${CMAKE_CURRENT_SOURCE_DIR})
set(SOFTWARE_COMPONENT_NAME ${CURDIR})

message(STATUS ">>>>>>>>>>>>>>>>>>>>>>> Component Start ${SOFTWARE_COMPONENT_NAME} <<<<<<<<<<<<<<<<<<<<<<<<<<")



message(STATUS ">>>>>>>>>>>>>>>>>>>>>>> Component End ${SOFTWARE_COMPONENT_NAME} <<<<<<<<<<<<<<<<<<<<<<<<<<")