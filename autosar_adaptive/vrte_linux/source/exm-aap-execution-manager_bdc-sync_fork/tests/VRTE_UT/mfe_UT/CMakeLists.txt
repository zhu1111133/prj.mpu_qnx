#==============================================================================
# C O P Y R I G H T
#------------------------------------------------------------------------------
# Copyright (c) 2019 by Robert Bosch GmbH. All rights reserved.
#
# This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
#==============================================================================

setup_unit_test_base()

target_sources(${THIS_TEST_NAME}
                PRIVATE
                main.cpp
                ManifestFrontEnd_UT.cpp
                ManifestFrontEnd_Alt_UT.cpp
                Database_UT.cpp
                FuncGroupData_UT.cpp
                ResourceGroupData_UT.cpp
                FuncGroupDefinition_UT.cpp
                FuncGroupStateDefinition_UT.cpp
                exm_config/src/ErrorHook.cpp
                exm_config/src/ExMConfig.cpp
                ${CMAKE_SOURCE_DIR}/deliverables/src/manifest_front_end/src/Database.cpp
                ${CMAKE_SOURCE_DIR}/deliverables/src/manifest_front_end/src/DependencyVerifier.cpp
                ${CMAKE_SOURCE_DIR}/deliverables/src/manifest_front_end/src/FuncGroupData.cpp
                ${CMAKE_SOURCE_DIR}/deliverables/src/manifest_front_end/src/ResourceGroupData.cpp
                ${CMAKE_SOURCE_DIR}/deliverables/src/manifest_front_end/src/FuncGroupDefinition.cpp
                ${CMAKE_SOURCE_DIR}/deliverables/src/manifest_front_end/src/ManifestFrontEndPlatform.cpp
                ${CMAKE_SOURCE_DIR}/deliverables/src/manifest_front_end/src/FuncGroupStateDefinition.cpp
                ${CMAKE_SOURCE_DIR}/deliverables/src/manifest_front_end/src/LoaderRegistrar.cpp
                ${CMAKE_SOURCE_DIR}/deliverables/src/manifest_front_end/src/InstancePriv.cpp
                )

target_link_libraries(${THIS_TEST_NAME}
    PRIVATE EXM::MFE
    PRIVATE EXM::UTILS
    PRIVATE ${GTEST_LIBS}
    PRIVATE EXM::TEST_COMMON
    PRIVATE test_support)
