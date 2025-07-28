# @copyright 2020-2023 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

include(VrteDiaTypedApi)
add_vrte_diagapi_library(DataElement_Typed_Interface_UT_lib
    TYPED_IFS
        "bosch/vrte/dia/dataelement_typed_interface_ut/dataelement_typed_interface_uint8_ut"
        "bosch/vrte/dia/dataelement_typed_interface_ut/dataelement_typed_interface_int8_ut"
        "bosch/vrte/dia/dataelement_typed_interface_ut/dataelement_typed_interface_uint16_ut"
        "bosch/vrte/dia/dataelement_typed_interface_ut/dataelement_typed_interface_int16_ut"
        "bosch/vrte/dia/dataelement_typed_interface_ut/dataelement_typed_interface_uint32_ut"
        "bosch/vrte/dia/dataelement_typed_interface_ut/dataelement_typed_interface_int32_ut"
        "bosch/vrte/dia/dataelement_typed_interface_ut/dataelement_typed_interface_float_ut"
        "bosch/vrte/dia/dataelement_typed_interface_ut/dataelement_typed_interface_bool_ut"
        "bosch/vrte/dia/dataelement_typed_interface_ut/dataelement_typed_interface_int16typearray_ut"
        "bosch/vrte/dia/dataelement_typed_interface_ut/dataelement_typed_interface_uint16typevector_ut"
    ARXMLS "${CMAKE_CURRENT_SOURCE_DIR}/arxml/${ARA_VERSION}/DataElement_Typed_Interface_UT.arxml"
)

add_vrte_ut(DataElement_Typed_Interface_UT
    SOURCES_CPP
    "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/tests/VRTE_UT/DataElement_Typed_Interface_UT/mocks/generic_data_element_mock.cpp"
    "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/tests/VRTE_UT/DataElement_Typed_Interface_UT/mocks/GenericDataElementImpl_mock.cpp"
    "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/tests/VRTE_UT/DataElement_Typed_Interface_UT/DataElement_Typed_Interface_uint8_UT.cpp"
    "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/tests/VRTE_UT/DataElement_Typed_Interface_UT/DataElement_Typed_Interface_int8_UT.cpp"
    "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/tests/VRTE_UT/DataElement_Typed_Interface_UT/DataElement_Typed_Interface_uint16_UT.cpp"
    "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/tests/VRTE_UT/DataElement_Typed_Interface_UT/DataElement_Typed_Interface_int16_UT.cpp"
    "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/tests/VRTE_UT/DataElement_Typed_Interface_UT/DataElement_Typed_Interface_uint32_UT.cpp"
    "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/tests/VRTE_UT/DataElement_Typed_Interface_UT/DataElement_Typed_Interface_int32_UT.cpp"
    "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/tests/VRTE_UT/DataElement_Typed_Interface_UT/DataElement_Typed_Interface_float_UT.cpp"
    "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/tests/VRTE_UT/DataElement_Typed_Interface_UT/DataElement_Typed_Interface_bool_UT.cpp"
    "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/tests/VRTE_UT/DataElement_Typed_Interface_UT/DataElement_Typed_Interface_int16typearray_UT.cpp"
    "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/tests/VRTE_UT/DataElement_Typed_Interface_UT/DataElement_Typed_Interface_uint16typevector_UT.cpp"

    INCLUDE_DIRS
    "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/tests/VRTE_UT/mocks/Logger"
    "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/tests/VRTE_UT/DataElement_Typed_Interface_UT"
    "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/tests/VRTE_UT/mocks"
    "${CMAKE_CURRENT_BINARY_DIR}"
    "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/tests/VRTE_UT/DataElement_Typed_Interface_UT/mocks"
    "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/libs/rb-diag/src"
    "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/libs/rb-diag/include"
)

# DataElement_Typed_Interface_UT_lib is not linked via:
#          target_link_libraries(DataElement_Typed_Interface_UT DataElement_Typed_Interface_UT_lib)
# because of the then linked in transitive dependency dia-aap-diagnostic-manager::rb-diag
# resulting in linker issues.
get_target_property(generated_cpps DataElement_Typed_Interface_UT_lib SOURCES)
target_sources(DataElement_Typed_Interface_UT PRIVATE ${generated_cpps})
