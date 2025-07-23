# @copyright 2020-2023 ETAS GmbH. All rights reserved.

include(VrteDiaTypedApi)
add_vrte_diagapi_library(DataIdentifier_Typed_Interface_UT_lib
    TYPED_IFS "bosch/vrte/dia/dataidentifier_typed_interface_ut/dataidentifier_typed_interface_ut"
    ARXMLS "${CMAKE_CURRENT_SOURCE_DIR}/arxml/${ARA_VERSION}/DataIdentifier_Typed_Interface_UT.arxml"
)

add_vrte_ut(DataIdentifier_Typed_Interface_UT
    SOURCES_CPP
    "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/tests/VRTE_UT/DataIdentifier_Typed_Interface_UT/DataIdentifier_Typed_Interface_UT.cpp"
    "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/tests/VRTE_UT/DataIdentifier_Typed_Interface_UT/mocks/generic_data_identifier_mock.cpp"
    "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/tests/VRTE_UT/DataIdentifier_Typed_Interface_UT/mocks/GenericDataIdentifierImpl_mock.cpp"
    # DataIdentifier_Typed_Interface_UT_lib is not linked via:
    #          target_link_libraries(DataIdentifier_Typed_Interface_UT DataIdentifier_Typed_Interface_UT_lib)
    # because of the then linked in transitive dependency dia-aap-diagnostic-manager::rb-diag
    # resulting in linker issues.
    "${CMAKE_CURRENT_BINARY_DIR}/bosch/vrte/dia/dataidentifier_typed_interface_ut/dataidentifier_typed_interface_ut.cpp"
    "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/libs/rb-diag/src/ara/diag/cancellation_handler.cpp"
    "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/libs/rb-diag/src/ara/diag/meta_info.cpp"

    INCLUDE_DIRS
    "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/tests/VRTE_UT/mocks/Logger"
    "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/tests/VRTE_UT/DataIdentifier_Typed_Interface_UT"
    "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/tests/VRTE_UT/mocks"
    "${CMAKE_CURRENT_BINARY_DIR}"
    "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/tests/VRTE_UT/DataIdentifier_Typed_Interface_UT/mocks"
    "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/libs/rb-diag/src"
    "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/libs/rb-diag/include"    
)
