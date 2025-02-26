# @copyright 2022-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

add_vrte_ct(Configuration_CT
    SOURCES_CPP
        "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/tests/VRTE_CT/Configuration_CT/Configuration_CT.cpp"
        "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/src/dia_EngineConfig.cpp"

    INCLUDE_DIRS
        "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/libs/dia_vrte_rbdiag_diagnosticservices/src"
        "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/libs/dia_vrteplugin_rbdiag_udsservices/src"
        "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/libs/rb-diag/src"

)

target_link_libraries(Configuration_CT
    PRIVATE
        rb-dm-flatcfg
        rb-dm-rbdiag-udsservices-vrte
        ${RB_DIAGNOSTIC_MANAGER_LIB_UKERNEL}
        ${RB_DIAGNOSTIC_MANAGER_LIB_ENGINE}
        ${RB_DIAGNOSTIC_MANAGER_LIB_PROPS}
        ${ECUCFG_LIB_LIBRARIES}
        dia_coreplugin_engine
        dia_coreplugin_routines
        dia_coreplugin_security
        dia_coreplugin_ecureset
        ${DIA_DIAGNOSTIC_MANAGER_LIB_ARACOM_SERVICE_INTERFACES}
        ${LOG_FRAMEWORK_IF_LIBRARIES}
        ${RB_DIAGNOSTIC_MANAGER_LIB_PERSISTENCE}
        ${RB_DIAGNOSTIC_MANAGER_LIB_DEM_BASE}
)
