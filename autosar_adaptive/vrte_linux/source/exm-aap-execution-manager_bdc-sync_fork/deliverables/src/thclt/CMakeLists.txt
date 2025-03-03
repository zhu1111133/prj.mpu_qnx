#==============================================================================
# C O P Y R I G H T
#------------------------------------------------------------------------------
# Copyright (c) 2017 by Robert Bosch GmbH. All rights reserved.
#
# This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
#==============================================================================

message(STATUS "SAFE_JSON_PARSER_LIB_INCLUDE_DIRS : ${SAFE_JSON_PARSER_LIB_INCLUDE_DIRS}")
message(STATUS "SAFE_JSON_PARSER_LIB_LIBRARIES : ${SAFE_JSON_PARSER_LIB_LIBRARIES}")

#Static library
add_library (thclt  src/Thread.cpp
                    src/ThreadAttr.cpp
                    src/ThreadAttrParser.cpp
                    src/ThreadAttrParserUtility.cpp)

add_library (EXM::THCLT ALIAS thclt)

set_target_properties(thclt PROPERTIES POSITION_INDEPENDENT_CODE True)

target_link_libraries(thclt EXM::UTILS
                            ${SAFE_JSON_PARSER_LIB_LIBRARIES})

target_include_directories(thclt PUBLIC ./inc/)
target_include_directories(thclt PUBLIC ${EM_APPL}/deliverables/inc)
target_include_directories(thclt PRIVATE ${EM_APPL}/deliverables/src/thclt/inc)
target_include_directories(thclt PRIVATE ${SAFE_JSON_PARSER_LIB_INCLUDE_DIRS})
