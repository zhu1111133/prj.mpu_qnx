#=====================================================================================
# C O P Y R I G H T
#-------------------------------------------------------------------------------------
# @copyright (c) 2023 by Robert Bosch GmbH and DENSO CORPORATION. All rights reserved.
#
# The reproduction, distribution and utilization of this file as
# well as the communication of its contents to others without express
# authorization is prohibited. Offenders will be held liable for the
# payment of damages. All rights reserved in the event of the grant
# of a patent, utility model or design.
#=====================================================================================

set(STATIC_NAME Non_Portable_Static_Exception)

add_executable(${STATIC_NAME}
 ${STATIC_NAME}.cpp
 core_exceptions.cpp
 )

 target_include_directories(${STATIC_NAME}
 PRIVATE
     ${PROJECT_SOURCE_DIR}/src
     $<BUILD_INTERFACE:${PROJECT_SOURCE_DIR}/src/ara/core>
     $<BUILD_INTERFACE:${PROJECT_SOURCE_DIR}/tests>
 )

 target_compile_options(${STATIC_NAME} PRIVATE -O -ggdb)

 # We deliberately suppress the -pedantic compiler warnings since this is an example UT for demonstration
 target_compile_options(${STATIC_NAME} PRIVATE -Wno-pedantic)

 # Link coretypes::Tesing automatically
 target_link_libraries(${STATIC_NAME}
     PRIVATE
         ara::core
         GTest::gmock_main
     )
