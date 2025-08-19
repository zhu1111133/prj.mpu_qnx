# ==============================================================================
# C O P Y R I G H T
# ------------------------------------------------------------------------------
# Copyright (c) 2020 by Robert Bosch GmbH. All rights reserved.
#
# This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
# ==============================================================================

add_executable(RbdiagUdsservicesTestApp
    "src/AuthenticationAppl.cpp"
    "src/GenericDataIdentifierServiceAppl.cpp"
    "src/GenericDataElementServiceAppl.cpp"
    "src/EcuResetRequestAppl.cpp"
    "src/DiagnosticConversationTest.cpp"
    "src/CancellationHandlerTest.cpp"
    "src/GenericUdsServiceAppl.cpp"
    "src/SecurityAccessAppl.cpp"
    "src/GenericRoutineControlServiceAppl.cpp"
    "src/main.cpp"
    "src/dataidentifier_typed_interface/dataidentifier_typed_interface_uint8_app.cpp"
    "src/dataidentifier_typed_interface/dataidentifier_typed_interface_int8_app.cpp"
    "src/dataidentifier_typed_interface/dataidentifier_typed_interface_uint16_app.cpp"
    "src/dataidentifier_typed_interface/dataidentifier_typed_interface_int16_app.cpp"
    "src/dataidentifier_typed_interface/dataidentifier_typed_interface_uint32_app.cpp"
    "src/dataidentifier_typed_interface/dataidentifier_typed_interface_int32_app.cpp"
    "src/dataidentifier_typed_interface/dataidentifier_typed_interface_float_app.cpp"
    "src/dataidentifier_typed_interface/dataidentifier_typed_interface_boolean_app.cpp"
    "src/dataidentifier_typed_interface/dataidentifier_typed_interface_array_int16_app.cpp"
    "src/dataidentifier_typed_interface/dataidentifier_typed_interface_vector_uint16_app.cpp"
    "src/dataelement_typed_interface/dataelement_typed_interface_uint8_app.cpp"
    "src/dataelement_typed_interface/dataelement_typed_interface_int8_app.cpp"
    "src/dataelement_typed_interface/dataelement_typed_interface_uint16_app.cpp"
    "src/dataelement_typed_interface/dataelement_typed_interface_int16_app.cpp"
    "src/dataelement_typed_interface/dataelement_typed_interface_uint32_app.cpp"
    "src/dataelement_typed_interface/dataelement_typed_interface_int32_app.cpp"
    "src/dataelement_typed_interface/dataelement_typed_interface_float_app.cpp"
    "src/dataelement_typed_interface/dataelement_typed_interface_boolean_app.cpp"
    "src/dataelement_typed_interface/dataelement_typed_interface_array_int16_app.cpp"
    "src/dataelement_typed_interface/dataelement_typed_interface_array_uint8_app.cpp"
    "src/dataelement_typed_interface/dataelement_typed_interface_vector_uint16_app.cpp"
    "src/routine_typed_interface/System_Supplier_Specific_Typed_Interface_Appl.cpp"
    "src/routine_typed_interface/routine_typed_interface_uint8_app.cpp"
    "src/routine_typed_interface/routine_typed_interface_int8_app.cpp"
    "src/routine_typed_interface/routine_typed_interface_uint16_app.cpp"
    "src/routine_typed_interface/routine_typed_interface_int16_app.cpp"
    "src/routine_typed_interface/routine_typed_interface_uint32_app.cpp"
    "src/routine_typed_interface/routine_typed_interface_int32_app.cpp"
    "src/routine_typed_interface/routine_typed_interface_float_app.cpp"
    "src/routine_typed_interface/routine_typed_interface_boolean_app.cpp"
    "src/routine_typed_interface/routine_typed_interface_vector_uint16_app.cpp"
    "src/routine_typed_interface/routine_typed_interface_array_int16_app.cpp"
    "src/routine_typed_interface/routine_typed_interface_uint8_uint16_app.cpp"
)

# Treat warnings as errors
target_compile_options(RbdiagUdsservicesTestApp PRIVATE
    "$<${COMPILER_SUPPORTS_WERROR}:-Werror>"
)

# Remarks to "add_vrte_diagapi_library":
# In RbdiagUdsservicesTestApp.arxml there are further typed interfaces not added below to the TYPED_IFS parameter:
# - ara/diag/dataelement_typed_interface/dataelement_interface_f1aa_rbdiagudsservicestestapp1_uint8_t
# - ara/diag/dataelement_typed_interface/dataelement_interface_f1aa_rbdiagudsservicestestapp1_uint16_t
# - ara/diag/dataelement_typed_interface/dataelement_interface_f1aa_rbdiagudsservicestestapp1_uint32_t
# - ara/diag/dataelement_typed_interface/dataelement_interface_f1aa_rbdiagudsservicestestapp1_int8_t
# - ara/diag/dataelement_typed_interface/dataelement_interface_f1ab_rbdiagudsservicestestapp1_uint8_t
# - ara/diag/dataelement_typed_interface/dataelement_interface_f1ab_rbdiagudsservicestestapp1_uint16_t
# - ara/diag/dataelement_typed_interface/dataelement_interface_f1ab_ucmaappkgmanager_uint32_t
# - ara/diag/dataelement_typed_interface/dataelement_interface_f1ab_ucmaappkgmanager_int8_t#
# This is by intention. These are tested via the generic dataelement interface.
# The sources which are produced by the vrte_fs_processor are not used.
include(VrteDiaTypedApi)
add_vrte_diagapi_library(RbdiagUdsservicesTestAppTypedInterfaces_lib
    TYPED_IFS
    "ara/diag/dataidentifier_typed_interface/dataidentifier_typed_interface_uint8"
    "ara/diag/dataidentifier_typed_interface/dataidentifier_typed_interface_int8"
    "ara/diag/dataidentifier_typed_interface/dataidentifier_typed_interface_uint16"
    "ara/diag/dataidentifier_typed_interface/dataidentifier_typed_interface_int16"
    "ara/diag/dataidentifier_typed_interface/dataidentifier_typed_interface_uint32"
    "ara/diag/dataidentifier_typed_interface/dataidentifier_typed_interface_int32"
    "ara/diag/dataidentifier_typed_interface/dataidentifier_typed_interface_float"
    "ara/diag/dataidentifier_typed_interface/dataidentifier_typed_interface_boolean"
    "ara/diag/dataidentifier_typed_interface/dataidentifier_typed_interface_array_int16"
    "ara/diag/dataidentifier_typed_interface/dataidentifier_typed_interface_vector_uint16"
    "ara/diag/dataelement_typed_interface/dataelement_typed_interface_uint8"
    "ara/diag/dataelement_typed_interface/dataelement_typed_interface_int8"
    "ara/diag/dataelement_typed_interface/dataelement_typed_interface_uint16"
    "ara/diag/dataelement_typed_interface/dataelement_typed_interface_int16"
    "ara/diag/dataelement_typed_interface/dataelement_typed_interface_uint32"
    "ara/diag/dataelement_typed_interface/dataelement_typed_interface_int32"
    "ara/diag/dataelement_typed_interface/dataelement_typed_interface_float"
    "ara/diag/dataelement_typed_interface/dataelement_typed_interface_boolean"
    "ara/diag/dataelement_typed_interface/dataelement_typed_interface_array_int16"
    "ara/diag/dataelement_typed_interface/dataelement_typed_interface_array_uint8"
    "ara/diag/dataelement_typed_interface/dataelement_typed_interface_vector_uint16"
    "ara/diag/routine_typed_interface/system_supplier_specific_typed_interface"
    "ara/diag/routine_typed_interface/routine_typed_interface_uint8"
    "ara/diag/routine_typed_interface/routine_typed_interface_int8"
    "ara/diag/routine_typed_interface/routine_typed_interface_uint16"
    "ara/diag/routine_typed_interface/routine_typed_interface_int16"
    "ara/diag/routine_typed_interface/routine_typed_interface_uint32"
    "ara/diag/routine_typed_interface/routine_typed_interface_int32"
    "ara/diag/routine_typed_interface/routine_typed_interface_float"
    "ara/diag/routine_typed_interface/routine_typed_interface_boolean"
    "ara/diag/routine_typed_interface/routine_typed_interface_array_int16"
    "ara/diag/routine_typed_interface/routine_typed_interface_vector_uint16"
    "ara/diag/routine_typed_interface/routine_typed_interface_uint8_uint16"
    ARXMLS "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/etc/${ARA_VERSION}/RbdiagUdsservicesTestApp.arxml"
)

find_package(Flatbuffers REQUIRED)

# Create the header(s) for TestAppData file
flatbuffers_generate_headers(
    TARGET
    RbdiagUdsservicesTestApp_flatbuffer_headers
    SCHEMAS
    src/TestAppData.fbs
    OUTPUT_DIR
    "${CMAKE_CURRENT_BINARY_DIR}/flatbuffer"
)

target_link_libraries(RbdiagUdsservicesTestApp
    PRIVATE
    RbdiagUdsservicesTestAppTypedInterfaces_lib
    ${DIA_DIAGNOSTIC_MANAGER_LIB_RB_DIAG}
    ${com-communication-manager_LIBRARIES}
    ${core-types_LIBRARIES}
    ${EXM_EXECUTIONCLIENT_LIB_LIBRARIES}
    "$<$<PLATFORM_ID:QNX>:socket>"
    Threads::Threads
    RbdiagUdsservicesTestApp_flatbuffer_headers
)

install(
    TARGETS RbdiagUdsservicesTestApp
    RUNTIME
    DESTINATION share/test
    COMPONENT bintest
)

install(
    FILES
    config/TestAppData.json
    src/TestAppData.fbs
    DESTINATION share/test
    COMPONENT bintest
)
