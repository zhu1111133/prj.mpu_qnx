#=============================================================================
# C O P Y R I G H T
#-----------------------------------------------------------------------------
# Copyright (c) 2023 by DENSO CORPORATION and Robert Bosch GmbH.
# All rights reserved.
#
# This file is property of DENSO CORPORATION and Robert Bosch GmbH. Any
# unauthorized copy, use or distribution is an offensive act against
# international law and may be prosecuted under federal law. Its content is
# company confidential.
#=============================================================================

setup_component_test_base()

target_sources(${THIS_TEST_NAME}
    PRIVATE
        E2ECheck_Skeleton_Method_CT.cpp
        E2EConfig_Proxy_Event_CT.cpp
        E2EConfig_Proxy_Event_S2S_CT.cpp
        E2EConfig_Proxy_Field_CT.cpp
        E2EConfig_Proxy_Method_CT.cpp
        E2EConfig_Skeleton_Event_CT.cpp
        E2EConfig_Skeleton_Event_S2S_CT.cpp
        E2EConfig_Skeleton_Field_CT.cpp
        E2EConfig_Skeleton_Method_CT.cpp
)

add_subdirectory(cfg)

target_link_libraries(${THIS_TEST_NAME}
    ${THIS_TEST_NAME}_comapi
    com_test_common
    pipc_tests_common
)

target_link_include_directories(${THIS_TEST_NAME} com_e2e)

add_test(${THIS_TEST_NAME} ${TESTING_RUNNER_CMD})
configure_file(test.json.in test.json @ONLY)
