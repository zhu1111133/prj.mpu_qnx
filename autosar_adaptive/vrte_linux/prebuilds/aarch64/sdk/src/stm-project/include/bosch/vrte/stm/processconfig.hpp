//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018-2021 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      include/bosch/vrte/stm/processconfig.hpp
/// @brief     Process config of StateManagement
/// @copyright Robert Bosch GmbH 2018-2021
/// @author    VRTE StM Team
//
//=============================================================================

#ifndef BOSCH_VRTE_STM_PROCESSCONFIG_HPP_INCLUDED
#define BOSCH_VRTE_STM_PROCESSCONFIG_HPP_INCLUDED

#include <string>
namespace bosch
{
namespace vrte
{
namespace stm
{

/// @brief: Short name of the RootSwComponentPrototype configured for the Executable. This name is configured in the
/// execution manifest of StateManagement process.
const std::string ROOT_SW_COMPONENT_PROTOTYPE_SHORT_NAME = "RootSwComponentPrototype_stm";

/// @brief: Short name of the Software Component Prototype for PHM related ports
const std::string SW_COMPONENT_PROTOTYPE_PHM_SHORT_NAME = "SwComponentPrototype_stm_phm";

/// @brief: Short name of the Software Component Prototype for PHM related ports
const std::string SW_COMPONENT_PROTOTYPE_DIAG_SHORT_NAME = "SwComponentPrototype_stm_diag";

/// @brief: Short name of the Software Component Prototype for EcuResetRequest related ports
const std::string SW_COMPONENT_PROTOTYPE_ECURESET_SHORT_NAME = "SwComponentPrototype_stm_ecureset";

/// @brief: Short name of the Executable defined for state management in execution manifest
const std::string STM_EXECUTABLE_SHORT_NAME = "rb_stm";

/// @brief: Name of port used to access persistency
const std::string PER_RPORT_NAME = "stm_db_port";

/// @brief: Name of Key to store the current status of an update session [true|false]
const std::string PER_KEY_UPDATE_SESSION = "update_session";
/// @brief: Value for update_session Key when update session is active
const std::string PER_VALUE_UPDATE_SESSION_ACTIVE = "true";
/// @brief: Value for update_session Key when update session is inactive
const std::string PER_VALUE_UPDATE_SESSION_INACTIVE = "false";

/// @brief: Name of Key to store the current status of rapid shutdown flag [true|false]
const std::string PER_KEY_RAPID_SHUTDOWN_REQUEST_SESSION = "rapid_shutdown_session";
/// @brief: Value for rapid_shutdown_request_session when it is enabled
const std::string PER_VALUE_RAPID_SHUTDOWN_ENABLED = "true";
/// @brief: Value for rapid_shutdown_request_session when it is disabled
const std::string PER_VALUE_RAPID_SHUTDOWN_DISABLED = "false";

/// @brief: Name of Key to store a semicolon-separated-list of function groups during an update session passed in the
/// method PrepareUpdate
const std::string PER_KEY_PREPARE_UPDATE = "FG_list_PrepareUpdate";

/// @brief: Name of Key to store semicolon-separated-list of function groups during an update session passed in the
/// method VerifyUpdate
const std::string PER_KEY_VERIFY_UPDATE = "FG_list_VerifyUpdate";

/// @brief: Name of Key to store semicolon-separated-list of function groups during an update session passed in the
/// method PrepareRollback
const std::string PER_KEY_PREPARE_ROLLBACK = "FG_list_PrepareRollback";

}  // namespace stm
}  // namespace vrte
}  // namespace bosch

#endif  // BOSCH_VRTE_STM_PROCESSCONFIG_HPP_INCLUDED
