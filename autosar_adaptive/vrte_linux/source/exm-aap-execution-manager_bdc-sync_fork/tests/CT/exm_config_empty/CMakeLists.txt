#==============================================================================
# C O P Y R I G H T
#------------------------------------------------------------------------------
# Copyright (c) 2019 by Robert Bosch GmbH. All rights reserved.
#
# This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
#==============================================================================

add_library (ExMConfig_empty SHARED
                ${EM_APPL}/deliverables/src/legacy_exm_config_empty/src/ExMConfig.cpp
                ${EM_APPL}/deliverables/src/legacy_exm_config_empty/src/ErrorHook.cpp
            )

add_library (EXM::LEGACY_CONFIG ALIAS ExMConfig_empty)

set_target_properties(ExMConfig_empty PROPERTIES OUTPUT_NAME "ExMConfig")

target_include_directories(ExMConfig_empty PUBLIC ${EM_APPL}/deliverables/src/legacy_exm_config_empty/src/)
target_include_directories(ExMConfig_empty PRIVATE ${EM_APPL}/deliverables/src/rep/inc)
target_include_directories(ExMConfig_empty PRIVATE ${EM_APPL}/deliverables/src/ldr/inc)
target_include_directories(ExMConfig_empty PRIVATE ${EM_APPL}/deliverables/src/utils/inc)
target_include_directories(ExMConfig_empty PRIVATE ${EM_APPL}/deliverables/src/log/inc)

install (TARGETS ExMConfig_empty DESTINATION tests/CT/exm_config_empty COMPONENT tests PERMISSIONS OWNER_READ OWNER_WRITE OWNER_EXECUTE)


setup_component_test_base()

add_custom_target(gtest_${THIS_TEST_NAME}_AUX)
add_dependencies(gtest_${THIS_TEST_NAME} gtest_${THIS_TEST_NAME}_AUX)
add_dependencies(gtest_${THIS_TEST_NAME}_AUX ExMConfig_empty)

target_sources(gtest_${THIS_TEST_NAME}
                PRIVATE
                main.cpp
                T_ExMConfig.cpp)

target_include_directories(gtest_${THIS_TEST_NAME} PUBLIC ${EM_APPL}/deliverables/src/legacy_exm_config_empty/src/)

target_link_libraries(gtest_${THIS_TEST_NAME}
    EXM::LEGACY_CONFIG
    EXM::MFE
    ${GTEST_LIBS}
    EXM::TEST_COMMON
    test_support)

if (NOT ${TARGET} STREQUAL "QNX")
    target_link_libraries (gtest_${THIS_TEST_NAME} rt pthread)
endif ()

#The following command will no longer be used after the intoduction of conan recipe for building CT
install (TARGETS gtest_${THIS_TEST_NAME} DESTINATION tests/CT/exm_config_empty COMPONENT tests
     PERMISSIONS OWNER_READ OWNER_WRITE OWNER_EXECUTE)



