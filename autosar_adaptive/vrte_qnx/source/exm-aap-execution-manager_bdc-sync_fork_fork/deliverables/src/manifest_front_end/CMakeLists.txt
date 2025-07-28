

#=====================================================================================
# C O P Y R I G H T
#-------------------------------------------------------------------------------------
# © 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
#
# The reproduction, distribution and utilization of this file as
# well as the communication of its contents to others without express
# authorization is prohibited. Offenders will be held liable for the
# payment of damages. All rights reserved in the event of the grant
# of a patent, utility model or design.
#=====================================================================================

add_library(mfe
  src/ManifestFrontEndPlatform.cpp
  src/Database.cpp
  src/InstancePriv.cpp
  src/FuncGroupDefinition.cpp
  src/FuncGroupStateDefinition.cpp
  src/FuncGroupData.cpp
  src/ResourceGroupData.cpp
  src/LoaderRegistrar.cpp
  src/DependencyVerifier.cpp
)

# Generate the flatcfg header file
add_dependencies(mfe EXM::CFGLDR_HDRONLY)

target_link_libraries(mfe
  EXM::EM_BASE
  EXM::UTILS
  EXM::PRD_BASE
  EXM::APL
  EXM::PRD
  EXM::LDR
  EXM::FGA
  EXM::CFGLDR_HDRONLY
  EXM::PSN
  vrte::pipc_sa
)

target_compile_definitions(mfe PUBLIC EXM_AR_VERSION_${AR_VERSION}=1)

add_library(EXM::MFE ALIAS mfe)

target_include_directories(mfe BEFORE PRIVATE
  ${EM_APPL}/deliverables/src/manifest_front_end/inc/
  ${EM_APPL}/deliverables/src/ldr/inc
  ${EM_APPL}/deliverables/src/manifest_front_end/inc
  ${EM_APPL}/deliverables/src/utils/inc
  ${EM_APPL}/deliverables/src/function_group_accessor/inc
  ${EM_APPL}/deliverables/src/config_loader/inc
  ${EM_APPL}/deliverables/src/app_launcher/inc
  ${EM_APPL}/deliverables/src/execution_manager_base/inc
  ${EM_APPL}/deliverables/src/log/inc
  ${EM_APPL}/deliverables/src/prd_base/inc
  ${EM_APPL}/deliverables/src/ldr/inc
  ${EM_APPL}/deliverables/src/process_state_notifier/inc
  ${EM_APPL}/deliverables/src/process_state_client/inc
  ${EM_APPL}/deliverables/inc/${AR_VERSION}
  ${EM_APPL}/deliverables/inc
)
