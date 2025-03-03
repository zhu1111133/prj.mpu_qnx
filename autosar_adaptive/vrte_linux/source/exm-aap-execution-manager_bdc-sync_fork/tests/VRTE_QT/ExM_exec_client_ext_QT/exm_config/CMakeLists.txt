#==============================================================================
# C O P Y R I G H T
#------------------------------------------------------------------------------
# Copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
#
# This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
#==============================================================================

set(EXM_CONFIG_LIB_NAME "ExMConfig-${THIS_TEST_NAME}")

set(EXM_CONFIG_SOURCE_FILE src/ExMConfig_manual.cpp)
if(${CONFIG_TYPE} STREQUAL "ECUCFG")
    set(EXM_CONFIG_SOURCE_FILE src/ExMConfig_ecucfg.cpp)
endif()

add_library (${EXM_CONFIG_LIB_NAME} SHARED
                src/ExMConfig.cpp
                ${EXM_CONFIG_SOURCE_FILE}
                src/ErrorHook.cpp
            )

            add_dependencies(
                ${THIS_TEST_NAME}-aux ${EXM_CONFIG_LIB_NAME}
              )
            
set_target_properties(${EXM_CONFIG_LIB_NAME} PROPERTIES OUTPUT_NAME "ExMConfig")
target_link_libraries(${EXM_CONFIG_LIB_NAME} 
                      EXM::LOG
                      EXM::UTILS)

target_include_directories(${EXM_CONFIG_LIB_NAME} PRIVATE ./src/)
target_include_directories(${EXM_CONFIG_LIB_NAME} PRIVATE ${EM_APPL}/deliverables/src/rep/inc)
target_include_directories(${EXM_CONFIG_LIB_NAME} PRIVATE ${EM_APPL}/deliverables/src/ldr/inc)
target_include_directories(${EXM_CONFIG_LIB_NAME} PRIVATE ${EM_APPL}/deliverables/src/utils/inc)

install (TARGETS ${EXM_CONFIG_LIB_NAME} DESTINATION tests/VRTE_QT/${THIS_TEST_NAME} COMPONENT VRTE_QT PERMISSIONS OWNER_READ OWNER_WRITE OWNER_EXECUTE)
