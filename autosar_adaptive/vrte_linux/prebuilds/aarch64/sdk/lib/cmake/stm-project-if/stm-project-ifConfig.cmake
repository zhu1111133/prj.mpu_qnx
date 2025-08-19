#==============================================================================
# C O P Y R I G H T
#------------------------------------------------------------------------------
# Copyright (c) 2018-2021 by Robert Bosch GmbH. All rights reserved.
#
# This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
#==============================================================================

# CMake package configuration for stm ara com interfaces
#
# Exported variables are:
# STM_AAP_STATE_MANAGER_INTERFACES_FOUND                             True when all the arxmls provided by STM are GIT_FOUND
# STM_AAP_STATE_MANAGER_IF_TRIGGERINOUT_MACHINE_STATE_ARXML          Definition of TriggerInOut_StateMachieState Service Interface
# STM_AAP_STATE_MANAGER_IF_TRIGGERINOUT_DEFAULT_FG_ARXML             Definition of TriggerInOut_StateDefaultFG Service Interface
# STM_AAP_STATE_MANAGER_IF_TRIGGERIN_GENERIC_ARXML                   Definition of TriggerIn_Generic Service Interface
# STM_AAP_STATE_MANAGER_IF_TRIGGEROUT_COMPONENT_STATE_REQUEST_ARXML  Definition of TriggerOut_ComponentStateRequest Service Interface
# STM_AAP_STATE_MANAGER_IF_TRIGGEROUT_COMPONENT_STATE_STATUS_ARXML   Definition of TriggerOut_ComponentStateStatus Service Interface
# STM_AAP_STATE_MANAGER_IF_TRIGGEROUT_OSM_STATE_ARXML                Definition of TriggerOut_OsmState Service Interface
# STM_AAP_STATE_MANAGER_IF_DATA_TYPES_ARXML                          Definition of common data types defined by STM
# STM_AAP_STATE_MANAGER_IF_UPDATE_REQUEST_DATA_TYPE_ARXML            Definition of data types used by Update Request Interface
# STM_AAP_STATE_MANAGER_IF_UPDATE_REQUEST_ARXML                      Definition of Update Request Interface

# Initialize the package

####### Expanded from @PACKAGE_INIT@ by configure_package_config_file() #######
####### Any changes to this file will be overwritten by the next CMake run ####
####### The input file was stm-project-ifConfig.cmake.in                            ########

get_filename_component(PACKAGE_PREFIX_DIR "${CMAKE_CURRENT_LIST_DIR}/../../../" ABSOLUTE)

macro(set_and_check _var _file)
  set(${_var} "${_file}")
  if(NOT EXISTS "${_file}")
    message(FATAL_ERROR "File or directory ${_file} referenced by variable ${_var} does not exist !")
  endif()
endmacro()

####################################################################################

# get the path of arxml directory. Set the path and check if it exists.
set_and_check(STM_AAP_STATE_MANAGER_INTERFACES_CONFIG_DIR  "${PACKAGE_PREFIX_DIR}/share/arxml")

# set the variables of arxml files

# TriggerInOut_StateMachieState Service Interface
set_and_check(STM_AAP_STATE_MANAGER_IF_TRIGGERINOUT_MACHINE_STATE_ARXML
     "${STM_AAP_STATE_MANAGER_INTERFACES_CONFIG_DIR}/stm-aap-state-manager-triggerinout-statemachinestate.arxml")

# TriggerInOut_StateDefaultFG Service Interface
set_and_check(STM_AAP_STATE_MANAGER_IF_TRIGGERINOUT_DEFAULT_FG_ARXML
     "${STM_AAP_STATE_MANAGER_INTERFACES_CONFIG_DIR}/stm-aap-state-manager-triggerinout-statedefaultfg.arxml")

# TriggerIn_Generic Service Interface
set_and_check(STM_AAP_STATE_MANAGER_IF_TRIGGERIN_GENERIC_ARXML
     "${STM_AAP_STATE_MANAGER_INTERFACES_CONFIG_DIR}/stm-aap-state-manager-triggerin_generic.arxml")

# TriggerOut_ComponentStateRequest Service Interface
set_and_check(STM_AAP_STATE_MANAGER_IF_TRIGGEROUT_COMPONENT_STATE_REQUEST_ARXML
     "${STM_AAP_STATE_MANAGER_INTERFACES_CONFIG_DIR}/stm-aap-state-manager-triggerout_componentstaterequest.arxml")

# TriggerOut_ComponentStateStatus Service Interface
set_and_check(STM_AAP_STATE_MANAGER_IF_TRIGGEROUT_COMPONENT_STATE_STATUS_ARXML
     "${STM_AAP_STATE_MANAGER_INTERFACES_CONFIG_DIR}/stm-aap-state-manager-triggerout_componentstatestatus.arxml")

# TriggerOut_OsmState Service Interface
set_and_check(STM_AAP_STATE_MANAGER_IF_TRIGGEROUT_OSM_STATE_ARXML
     "${STM_AAP_STATE_MANAGER_INTERFACES_CONFIG_DIR}/stm-aap-state-manager-triggerout_osmstate.arxml")

# Common data types defined by STM
set_and_check(STM_AAP_STATE_MANAGER_IF_DATA_TYPES_ARXML
     "${STM_AAP_STATE_MANAGER_INTERFACES_CONFIG_DIR}/stm-aap-state-manager-datatypes.arxml")

# Definition of data types used by Update Request Interface
set_and_check(STM_AAP_STATE_MANAGER_IF_UPDATE_REQUEST_DATA_TYPE_ARXML
    "${STM_AAP_STATE_MANAGER_INTERFACES_CONFIG_DIR}/stm-aap-state-manager-update_request_datatypes.arxml")

# Definition of Update Request Interface
set_and_check(STM_AAP_STATE_MANAGER_IF_UPDATE_REQUEST_ARXML
"${STM_AAP_STATE_MANAGER_INTERFACES_CONFIG_DIR}/stm-aap-state-manager-update_request.arxml")
