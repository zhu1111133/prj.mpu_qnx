#==============================================================================
# C O P Y R I G H T
#------------------------------------------------------------------------------
# Copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
#
# This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
#==============================================================================
add_library (exmconfig_threadclient SHARED
                src/ExMConfig.cpp
                src/ErrorHook.cpp
            )

            add_dependencies(
              ${THIS_TEST_NAME}-aux exmconfig_threadclient
            )

target_link_libraries(exmconfig_threadclient EXM::LOG) 

set_target_properties(exmconfig_threadclient PROPERTIES OUTPUT_NAME "ExMConfig")
            
target_include_directories(exmconfig_threadclient PRIVATE ./src/)
target_include_directories(exmconfig_threadclient PRIVATE ${EM_APPL}/deliverables/src/rep/inc)
target_include_directories(exmconfig_threadclient PRIVATE ${EM_APPL}/deliverables/src/ldr/inc)
target_include_directories(exmconfig_threadclient PRIVATE ${EM_APPL}/deliverables/src/utils/inc)

if (${OLD_QTs}  MATCHES "TRUE" )
  install (TARGETS exmconfig_threadclient DESTINATION tests/VRTE_QT/${THIS_TEST_NAME} COMPONENT VRTE_QT PERMISSIONS OWNER_READ OWNER_WRITE OWNER_EXECUTE)
else ()
endif ()
