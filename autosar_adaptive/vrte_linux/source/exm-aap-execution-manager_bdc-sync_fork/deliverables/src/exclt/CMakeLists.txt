#==============================================================================
# C O P Y R I G H T
#------------------------------------------------------------------------------
# Copyright (c) 2017 by Robert Bosch GmbH. All rights reserved.
#
# This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
#==============================================================================
set( SRC_EXCLT
           ${EM_APPL}/deliverables/src/exclt/src/ExecutionClientImpl.cpp
           ${EM_APPL}/deliverables/src/exclt/src/ExecutionClientExt.cpp
           ${EM_APPL}/deliverables/src/exclt/src/ExecutionClientExtImpl.cpp
           CACHE STRING "Sources for exclt"
           )

#Static library
add_library (exclt ${SRC_EXCLT})

add_library (EXM::EXCLT ALIAS exclt)

set_target_properties(exclt PROPERTIES POSITION_INDEPENDENT_CODE True)

target_link_libraries(exclt EXM::UTILS)

target_include_directories(exclt PUBLIC ${EM_APPL}/deliverables/inc/)
target_include_directories(exclt PUBLIC ${EM_APPL}/deliverables/src/exclt/inc/)

if(TARGET exm_execution_client)
    install (TARGETS exclt DESTINATION lib COMPONENT exm_execution_client PERMISSIONS OWNER_READ OWNER_WRITE OWNER_EXECUTE)
endif()