# Exported variables are:
# ARA_PHM_ARXML_DIR                             Path to the directory containing phm static arxml files
# ARA_PHM_COMMUNICATION_DEPLOYMENT_GENERATOR    Path to the java file implementing the M2M update for generating explicit IPC deployment

# build the current directory path
get_filename_component(ARA_PHM_CONFIG_DIR "${CMAKE_CURRENT_LIST_FILE}" PATH)
# build the directory path containing Arxml files
get_filename_component(ARA_PHM_ARXML_DIR "${ARA_PHM_CONFIG_DIR}/../../../share/arxml/base/ara-phm-daemon" ABSOLUTE)
# CommunicationDeployment Model2Model jar file
get_filename_component(ARA_PHM_COMMUNICATION_DEPLOYMENT_GENERATOR "${ARA_PHM_CONFIG_DIR}/../../../share/arxml/src/generator/phm/CommunicationDeployment.java" ABSOLUTE)

# The file is not part of the sdk, currently the m2m macro is only tested internally
if (EXISTS "${CMAKE_CURRENT_LIST_DIR}/ara-phm-daemon-helper.cmake")
    include("${CMAKE_CURRENT_LIST_DIR}/ara-phm-daemon-helper.cmake")
endif()
