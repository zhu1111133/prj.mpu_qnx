# =====================================================================================
# C O P Y R I G H T
# -------------------------------------------------------------------------------------
# © 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
#
# The reproduction, distribution and utilization of this file as
# well as the communication of its contents to others without express
# authorization is prohibited. Offenders will be held liable for the
# payment of damages. All rights reserved in the event of the grant
# of a patent, utility model or design.
# =====================================================================================

message(STATUS "SAFE_JSON_PARSER_LIB_INCLUDE_DIRS : ${SAFE_JSON_PARSER_LIB_INCLUDE_DIRS}")
message(STATUS "SAFE_JSON_PARSER_LIB_LIBRARIES : ${SAFE_JSON_PARSER_LIB_LIBRARIES}")

# Static library
add_library(thclt SHARED
    src/Thread.cpp
    src/ThreadAttr.cpp
    src/ThreadAttrParser.cpp
    src/ThreadAttrParserUtility.cpp)

add_library(EXM::THCLT ALIAS thclt)

set_target_properties(thclt PROPERTIES POSITION_INDEPENDENT_CODE True)
set_target_properties(thclt PROPERTIES OUTPUT_NAME "rb-thclt")

target_link_libraries(thclt EXM::UTILS
    ${SAFE_JSON_PARSER_LIB_LIBRARIES})

target_include_directories(thclt BEFORE PRIVATE
    ${SAFE_JSON_PARSER_LIB_INCLUDE_DIRS}
    ../../inc
    ../utils/inc
    ../log/inc
)

if(TARGET exm_execution_client)
    install(TARGETS thclt DESTINATION lib COMPONENT exm_execution_client)
elseif(TARGET exm_state_client)
    install(TARGETS thclt DESTINATION lib COMPONENT exm_state_client)
endif()
