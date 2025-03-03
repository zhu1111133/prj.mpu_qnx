# @copyright 2020-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

include(VrteDiaTypedApi)
add_vrte_diagapi_library(SerializerUtil_UT_lib
    TYPED_IFS "serializerutil_ut/serializerutil_ut"
    ARXMLS "${CMAKE_CURRENT_SOURCE_DIR}/arxml/${ARA_VERSION}/SerializerUtil_UT.arxml"
)

add_vrte_ut(SerializerUtil_UT
    SOURCES_CPP
    "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/tests/VRTE_UT/SerializerUtil_UT/SerializerUtil_UT.cpp"
    # the following cpp source file is not used but added, that the needed header file
    #     typed_interface_serializer_util.h
    # is generated. In this UT only this header file is tested.
    "${CMAKE_CURRENT_BINARY_DIR}/serializerutil_ut/serializerutil_ut.cpp"

    INCLUDE_DIRS
    "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/tests/VRTE_UT/SerializerUtil_UT/mocks"
    "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/tests/VRTE_UT/mocks/Logger"
    "${CMAKE_CURRENT_BINARY_DIR}"
    "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/tests/VRTE_UT/SerializerUtil_UT"
    "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/tests/VRTE_UT/mocks"
    "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/libs/rb-diag/include"
)
