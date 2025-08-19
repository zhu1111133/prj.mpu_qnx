//====================================================================================
// C O P Y R I G H T
//------------------------------------------------------------------------------------
// © 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//====================================================================================

/// @file      StateMachine.hpp
/// @brief     Header file for StateMachine class
/// @copyright 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation
/// @author

#ifndef _STATEMACHINE_HPP_INCLUDED
#define _STATEMACHINE_HPP_INCLUDED

#include <cstdint>

#include "ldr/InstanceState.hpp"
#include "log/Debug.hpp"

namespace exm
{
namespace ldr
{
/// @class    StateMachine
/// @brief    StateMachine class hold state information of an Instance
class StateMachine
{
public:
    ///< @brief StateMachine Constructor , initializes to state to EMPTY
    StateMachine();

    ///< @brief StateMachine Destructor
    ~StateMachine() = default;

    /// @brief No copy constructor needed.
    StateMachine(const StateMachine&) = delete;

    /// @brief No copy assignment operator needed.
    StateMachine& operator=(const StateMachine&) = delete;

    // rule of five
    StateMachine(StateMachine&&) = delete;
    StateMachine& operator=(StateMachine&&) = delete;

    /// @brief Get the current state
    /// @return Instance state
    InstanceState get_state()
    {
        return state;
    }

    /// @brief Set the current state
    /// @param[in] state_ Instance state
    /// @return status of the function call
    /// @retval 0 = success
    /// @retval -1 = failed
    int8_t set_state(InstanceState state_);

    /// @brief clear error_code and set the current state INSTALLING
    void reload_state()
    {
        state = InstanceState::INSTALLING;
        error_code = ErrorCodeInstance::ERROR_NONE;
    }

    /// @brief set error_code and call set_state(ERROR)
    /// @param[in] code Error code
    /// @return status of the function call
    /// @retval 0 = success
    /// @retval -1 = failed
    int32_t set_error_state(ErrorCodeInstance code)
    {
        error_code = code;
        return set_state(InstanceState::ERROR);
    }

    /// @brief Get the error code
    /// @return Error code
    ErrorCodeInstance get_error_code()
    {
        return error_code;
    }

private:
    InstanceState state;          ///< @brief State machine variable to hold current state information  */
    ErrorCodeInstance error_code; ///< @brief error code representing the ERROR state */
};

} // namespace ldr
} /* namespace exm */
#endif
