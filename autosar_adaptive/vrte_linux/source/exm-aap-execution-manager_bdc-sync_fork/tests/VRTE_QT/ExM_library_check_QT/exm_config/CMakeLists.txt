#==============================================================================
# C O P Y R I G H T
#------------------------------------------------------------------------------
# Copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
#
# This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
#==============================================================================

add_library (ExMConfig_${THIS_TEST_NAME} SHARED
                src/ExMConfig.cpp
                src/ErrorHook.cpp
            )

            add_dependencies(
                ${THIS_TEST_NAME}-aux ExMConfig_${THIS_TEST_NAME}
              )

# Build libExMConfig with a restricted set of libraries
set (CMAKE_SHARED_LINKER_FLAGS "${CMAKE_SHARED_LINKER_FLAGS} ${ADDITIONAL_LINKER_FLAGS}")

set_target_properties(ExMConfig_${THIS_TEST_NAME} PROPERTIES OUTPUT_NAME "ExMConfig")
target_link_libraries(ExMConfig_${THIS_TEST_NAME} EXM::LOG)

target_include_directories(ExMConfig_${THIS_TEST_NAME} PRIVATE ./src/)
target_include_directories(ExMConfig_${THIS_TEST_NAME} PRIVATE ${EM_APPL}/deliverables/src/rep/inc)
target_include_directories(ExMConfig_${THIS_TEST_NAME} PRIVATE ${EM_APPL}/deliverables/src/ldr/inc)
target_include_directories(ExMConfig_${THIS_TEST_NAME} PRIVATE ${EM_APPL}/deliverables/src/utils/inc)

install (TARGETS ExMConfig_${THIS_TEST_NAME} DESTINATION tests/VRTE_QT/${THIS_TEST_NAME} COMPONENT VRTE_QT PERMISSIONS OWNER_READ OWNER_WRITE OWNER_EXECUTE)