#ifndef BOSCH_VRTE_STM_PROCESSCONFIG_HPP_INCLUDED
#define BOSCH_VRTE_STM_PROCESSCONFIG_HPP_INCLUDED

#include <string>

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

/// @brief: Name of port used to access persistency
const std::string PER_SYSMODE_RPORT_NAME = "rp_persis_sysmode";

/// @brief: Value for update_session Key when update session is active
const std::string PER_VALUE_UPDATE_SESSION_ACTIVE = "true";
/// @brief: Value for update_session Key when update session is inactive
const std::string PER_VALUE_UPDATE_SESSION_INACTIVE = "false";

/// @brief: Name of Key to store the current status of rapid shutdown flag [true|false]
const std::string PER_KEY_RAPID_SHUTDOWN_REQUEST_SESSION = "rapid_shutdown_session";
/// @brief: Value for rapid_shutdown_request_session when it is enabled
const std::string PER_VALUE_CLONE_STATE_TRUE = "true";
/// @brief: Value for rapid_shutdown_request_session when it is disabled
const std::string PER_VALUE_CLONE_STATE_FALSE = "false";

const std::string PER_KEY_SYSMODE = "sysmode";

const std::string PER_KEY_CLONE_STATE = "clone_state";

}  // namespace stm


#endif  // BOSCH_VRTE_STM_PROCESSCONFIG_HPP_INCLUDED
