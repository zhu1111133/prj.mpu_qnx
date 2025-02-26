# ********************************************************************************************************************
# *                                                                                                                  *
# * Copyright (c) 2022 DENSO Corporation. All rights reserved.                                                       *
# * The reproduction, distribution and utilization of this document as well as the communication of its contents to  *
# * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.   *
# * All rights reserved in the event of the grant of a patent, utility model or design.                              *
# *                                                                                                                  *
# ********************************************************************************************************************
include(vrteb_fs_cli)

setup_unit_test_base()

file(GLOB_RECURSE
    ARXML_FILES
    ${CMAKE_CURRENT_SOURCE_DIR}/arxml/${ARA_VERSION}/*.arxml
)

target_sources(${THIS_TEST_NAME} PRIVATE
    main.cpp
    ConfigDriver_UT.cpp
    ${CMAKE_SOURCE_DIR}/tests/common/mocks_flatcfg/cfgldr/ar-21-11/GlobalVariablesExmFlatcfgGenerated.cpp
)

target_link_libraries(${THIS_TEST_NAME}
    PRIVATE EXM::CFGLDR
    PRIVATE EXM::MFE
    PRIVATE EXM::UTILS
    PRIVATE EXM::TEST_COMMON
    PRIVATE EXM::TEST_SUPPORT
)


include_directories(${THIS_TEST_NAME} BEFORE PRIVATE
    ${CMAKE_SOURCE_DIR}/tests/common/mocks_flatcfg
)

target_include_directories(${THIS_TEST_NAME} BEFORE PRIVATE
    ${EM_APPL}/deliverables/src/utils/inc
)
target_include_directories(${THIS_TEST_NAME}
    BEFORE PRIVATE ${EM_APPL}/deliverables/src/config_loader/inc/cfgldr/
                   ${EM_APPL}/deliverables/src/utils/inc
)


