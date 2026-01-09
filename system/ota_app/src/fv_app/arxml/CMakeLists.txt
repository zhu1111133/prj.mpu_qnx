# @file CMakeLists.txt
# @copyright 2022 DENSO Corporation. All rights reserved.

################################################################################
## Install arxml files
################################################################################
set(ARXML_INSTALL_DIR "share/arxml" CACHE INTERNAL "")
install(FILES
  ${CMAKE_CURRENT_SOURCE_DIR}/${ARA_VERSION}/ucm-vpkgmanager.arxml
  ${CMAKE_CURRENT_SOURCE_DIR}/${ARA_VERSION}/sample_ucm_vehicledriver-instance.arxml
  ${CMAKE_CURRENT_SOURCE_DIR}/${ARA_VERSION}/sample_ucm_vehiclestatemgr-instance.arxml
  DESTINATION ${ARXML_INSTALL_DIR} 
  COMPONENT vpkgmanager.dev)

add_subdirectory(ar-21-11/persistence)
