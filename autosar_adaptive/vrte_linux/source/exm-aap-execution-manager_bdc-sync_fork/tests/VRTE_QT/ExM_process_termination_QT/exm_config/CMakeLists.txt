#==============================================================================
# C O P Y R I G H T
#------------------------------------------------------------------------------
# Copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
#
# This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
#==============================================================================

add_library (ExMConfig_process_termination_QT SHARED
                src/ExMConfig.cpp
                src/ErrorHook.cpp
            )

            add_dependencies(
                ${THIS_TEST_NAME}-aux ExMConfig_process_termination_QT
              )

set_target_properties(ExMConfig_process_termination_QT PROPERTIES OUTPUT_NAME "ExMConfig")

target_include_directories(ExMConfig_process_termination_QT PRIVATE ./src/)
target_include_directories(ExMConfig_process_termination_QT PRIVATE ${EM_APPL}/deliverables/src/rep/inc)
target_include_directories(ExMConfig_process_termination_QT PRIVATE ${EM_APPL}/deliverables/src/ldr/inc)
target_include_directories(ExMConfig_process_termination_QT PRIVATE ${EM_APPL}/deliverables/src/utils/inc)
target_include_directories(ExMConfig_process_termination_QT PRIVATE ${EM_APPL}/deliverables/src/config_loader/inc)
target_include_directories(ExMConfig_process_termination_QT PRIVATE ${EM_APPL}/deliverables/src/manifest_front_end/inc)

target_link_libraries(ExMConfig_process_termination_QT EXM::TEST_COMMON )

install (TARGETS ExMConfig_process_termination_QT DESTINATION tests/VRTE_QT/${THIS_TEST_NAME} COMPONENT VRTE_QT PERMISSIONS OWNER_READ OWNER_WRITE OWNER_EXECUTE)
