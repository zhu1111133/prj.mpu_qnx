# ==============================================================================
# C O P Y R I G H T
# ------------------------------------------------------------------------------
# Copyright (c) 2021 by Robert Bosch GmbH. All rights reserved.
#
# This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
# ==============================================================================

setup_unit_test_base()

target_sources(${THIS_TEST_NAME}
    PRIVATE
        Proxy_UT.cpp
        ProxyFactoryImplicit_UT.cpp
        ProxyFactoryIpc_UT.cpp
        ProxyFactorySomeip_UT.cpp
        SkeletonFactoryImplicit_UT.cpp
        SkeletonFactoryIpc_UT.cpp
        SkeletonFactorySomeIp_UT.cpp
        SkeletonWithMethods_UT.cpp
)

target_link_include_directories(${THIS_TEST_NAME}
    binding
    com_s2s
    com_sd
)

target_link_include_directories(${THIS_TEST_NAME}
    binding_pipc
    service_deployment
)

target_link_libraries(${THIS_TEST_NAME} PRIVATE
    ara_com
    com_test_common
    pipc_tests_common
)



