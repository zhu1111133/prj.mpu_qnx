# \copyright (c) 2022 Robert Bosch GmbH
#
# The reproduction, distribution and utilization of this file as
# well as the communication of its contents to others without express
# authorization is prohibited. Offenders will be held liable for the
# payment of damages. All rights reserved in the event of the grant
# of a patent, utility model or design.
#

add_vrte_ct(Configuration_CT
    SOURCES_CPP
        "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/tests/VRTE_CT/Configuration_CT/Configuration_CT.cpp"
        "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/src/dia_EngineConfig.cpp"

    INCLUDE_DIRS
        "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/libs/dia_vrteplugin_rbdiag_udsservices/src"
        "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/libs/rb-diag/src"

)

target_link_libraries(Configuration_CT
    PRIVATE
        ${DIA_DIAGNOSTIC_MANAGER_LIB_VRTE_DMCONFIG}
        ${DIA_DIAGNOSTIC_MANAGER_LIB_VRTE_FLATCFG}
        ${DIA_DIAGNOSTIC_MANAGER_LIB_VRTE_RBDIAG_UDSSERVICES}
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
        ${RB_DIAGNOSTIC_MANAGER_LIB_DEM_BASE}
)
