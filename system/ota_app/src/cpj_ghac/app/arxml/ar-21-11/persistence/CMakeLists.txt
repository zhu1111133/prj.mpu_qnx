# @file CMakeLists.txt
# @copyright 2022 DENSO Corporation. All rights reserved.

################################################################################
## Install arxml files
################################################################################
include(vrteb_fs_cli)

set(ARXML_INSTALL_DIR "share/arxml" CACHE INTERNAL "")
vrteb_generate_ecucfg(
    OUTDIR 
      "${PROJECT_BINARY_DIR}/arxml/ar-21-11/persistence/flatcfg/ucmm_per_flatcfg_lib"
    ECUCFG_LIB 
      ucmm_per_flatcfg_lib_vrte_fs
    ECUCFG_COMMAND
      "flatbuffers"
    ARXML 
      ${CMAKE_CURRENT_SOURCE_DIR}/software_cluster.arxml
      ${CMAKE_CURRENT_SOURCE_DIR}/machine_manifest.arxml
      ${CMAKE_CURRENT_SOURCE_DIR}/execution_manifest.arxml
      ${CMAKE_CURRENT_SOURCE_DIR}/persistency_ucmm_application_design.arxml
      ${CMAKE_CURRENT_SOURCE_DIR}/ucmm_persistence_deployment.arxml
    BINARY_SCHEMA
      "${PROJECT_BINARY_DIR}/arxml/ar-21-11/persistence/flatcfg/ucmm_per_flatcfg_lib/str_flatcfg.fbs"
    BINARY_JSON_DATA
      "${PROJECT_BINARY_DIR}/arxml/ar-21-11/persistence/flatcfg/ucmm_per_flatcfg_lib/swcl_1/str_persistency_ucmm__SWCL_1_flatcfg.json"
    FC_NAME
      "str"
    OTHER_TOOL_OPTIONS
      "-sc" "SWCL_1"
)
  
install(FILES
  ${CMAKE_CURRENT_SOURCE_DIR}/software_cluster.arxml
  ${CMAKE_CURRENT_SOURCE_DIR}/machine_manifest.arxml
  ${CMAKE_CURRENT_SOURCE_DIR}/execution_manifest.arxml
  ${CMAKE_CURRENT_SOURCE_DIR}/persistency_ucmm_application_design.arxml
  ${CMAKE_CURRENT_SOURCE_DIR}/ucmm_persistence_deployment.arxml
  DESTINATION ${ARXML_INSTALL_DIR} 
  COMPONENT vpkgmanager.dev)
