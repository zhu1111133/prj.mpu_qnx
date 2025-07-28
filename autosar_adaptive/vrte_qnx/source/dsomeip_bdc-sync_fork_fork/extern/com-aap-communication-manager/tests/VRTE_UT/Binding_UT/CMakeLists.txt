#=====================================================================================
# C O P Y R I G H T
#-------------------------------------------------------------------------------------
# @copyright (c) 2020-2024 Robert Bosch GmbH/ETAS GmbH. All rights reserved.
#
# The reproduction, distribution and utilization of this file as
# well as the communication of its contents to others without express
# authorization is prohibited. Offenders will be held liable for the
# payment of damages. All rights reserved in the event of the grant
# of a patent, utility model or design.
#=====================================================================================

setup_unit_test_base()

target_sources(${THIS_TEST_NAME}
    PRIVATE
        CallerClassFireForgetSerialized_UT.cpp
        CallerClassSerialized_UT.cpp
        FieldPublisher_UT.cpp
        FieldSubscriber_UT.cpp
        MethodQueue_UT.cpp
        SerializedSample_UT.cpp
        SomeipHeaderGen_UT.cpp
)

target_link_libraries(${THIS_TEST_NAME} PRIVATE
    com_test_common
    core-types
)

target_link_include_directories(${THIS_TEST_NAME}
    binding
)
