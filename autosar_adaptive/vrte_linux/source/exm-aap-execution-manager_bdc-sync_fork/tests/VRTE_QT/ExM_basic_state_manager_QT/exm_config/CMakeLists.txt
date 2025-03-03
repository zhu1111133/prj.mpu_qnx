#==============================================================================
# C O P Y R I G H T
#------------------------------------------------------------------------------
# Copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
#
# This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
#==============================================================================

add_library (ExMConfig_basic_state_manager SHARED
                src/ExMConfig.cpp
                src/ErrorHook.cpp
            )

add_dependencies(
    ${THIS_TEST_NAME}-aux ExMConfig_basic_state_manager
)
            

set_target_properties(ExMConfig_basic_state_manager PROPERTIES OUTPUT_NAME "ExMConfig")

target_link_libraries(ExMConfig_basic_state_manager EXM::LOG)

target_include_directories(ExMConfig_basic_state_manager PRIVATE ./src/)
target_include_directories(ExMConfig_basic_state_manager PRIVATE ${EM_APPL}/deliverables/src/rep/inc)
target_include_directories(ExMConfig_basic_state_manager PRIVATE ${EM_APPL}/deliverables/src/ldr/inc)
target_include_directories(ExMConfig_basic_state_manager PRIVATE ${EM_APPL}/deliverables/src/utils/inc)

install (TARGETS ExMConfig_basic_state_manager DESTINATION tests/VRTE_QT/${THIS_TEST_NAME} COMPONENT VRTE_QT PERMISSIONS OWNER_READ OWNER_WRITE OWNER_EXECUTE)