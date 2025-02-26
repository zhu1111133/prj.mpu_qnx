
# ===================================================================================
#  C O P Y R I G H T
# -----------------------------------------------------------------------------------
# © 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
#
# The reproduction, distribution and utilization of this file as
# well as the communication of its contents to others without express
# authorization is prohibited. Offenders will be held liable for the
# payment of damages. All rights reserved in the event of the grant
# of a patent, utility model or design.
# ===================================================================================
#
#  This configuration has:
#   - no AUTOSAR configuration
#   - ExM scheduling policy and priority configuration
#   - QNX security policy configuration
#   - no error hooks implementation
#
# =============================================================================

add_library(secpol_impl_dummy src/SecurityPolicy.cpp)
target_link_libraries(secpol_impl_dummy EXM::LOG EXM::UTILS secpol)
set_property(TARGET secpol_impl_dummy PROPERTY POSITION_INDEPENDENT_CODE True)
add_library(EXM::SECPOL_IMPL_DUMMY ALIAS secpol_impl_dummy)
target_include_directories(secpol_impl_dummy PRIVATE ./src/)
target_include_directories(secpol_impl_dummy PRIVATE ${EM_APPL}/deliverables/src/rep/inc)
target_include_directories(secpol_impl_dummy PRIVATE ${EM_APPL}/deliverables/src/ldr/inc)
target_include_directories(secpol_impl_dummy BEFORE PRIVATE ${EM_APPL}/deliverables/src/utils/inc)
target_include_directories(secpol_impl_dummy PRIVATE ${EM_APPL}/deliverables/src/log/inc)

add_library(ExMConfig_qnx_security_policy_dummy SHARED
               src/ExMConfig.cpp
               src/ErrorHook.cpp
           )

set_target_properties(ExMConfig_qnx_security_policy_dummy PROPERTIES OUTPUT_NAME "ExMConfig")

target_link_libraries(ExMConfig_qnx_security_policy_dummy EXM::LOG EXM::SECPOL_IMPL_DUMMY EXM::UTILS)

target_include_directories(ExMConfig_qnx_security_policy_dummy PRIVATE ./src/)
target_include_directories(ExMConfig_qnx_security_policy_dummy PRIVATE ${EM_APPL}/deliverables/src/rep/inc)
target_include_directories(ExMConfig_qnx_security_policy_dummy PRIVATE ${EM_APPL}/deliverables/src/ldr/inc)
target_include_directories(ExMConfig_qnx_security_policy_dummy PRIVATE ${EM_APPL}/deliverables/src/utils/inc)
target_include_directories(ExMConfig_qnx_security_policy_dummy PRIVATE ${EM_APPL}/deliverables/src/log/inc)

install (TARGETS ExMConfig_qnx_security_policy_dummy DESTINATION exm-aap-execution-manager/lib/qnx_security_policy_dummy/ COMPONENT VRTE_BT PERMISSIONS OWNER_READ OWNER_WRITE OWNER_EXECUTE)

add_dependencies(
    VRTE_BT ExMConfig_qnx_security_policy_dummy
)

add_subdirectory(secpol)

