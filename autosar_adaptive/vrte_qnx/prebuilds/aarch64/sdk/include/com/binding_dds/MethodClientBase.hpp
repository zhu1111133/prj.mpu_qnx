//===============================================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------------------------
// @copyright (c) 2025 Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as well as the communication of
// its contents to others without express authorization is prohibited. Offenders will be held
// liable for the payment of damages. All rights reserved in the event of the grant of a patent,
// utility model or design.
//===============================================================================================

#ifndef COM_BINDING_DDS_METHODCLIENTBASE_HPP
#define COM_BINDING_DDS_METHODCLIENTBASE_HPP

#include "ara/com/IProxyMethod.hpp"
#include "ara/core/promise.h"
#include "utils/Logger.hpp"

namespace com
{
namespace binding_dds
{
/**
 * @brief Base class to provide common functionality.
 *
 * The common functionality provided includes request handling and two callback variants,
 * one for void output and one for all other.
 *
 * @tparam TOutput The output type of the method call.
 * @tparam TArgs Variadic template argument for the input args.
 *
 * @todo
 * Support for E2E is missing.
 */

template<typename TOutput, typename... TArgs>
class MethodClientBase : public ara::com::IProxyMethod<TOutput, TArgs...>
{

public:
    using E2ESMState            = ara::com::e2e::SMState;

    MethodClientBase()
    {

    }

    void init() override
    {
        utils::Logger::GetInstance().LogWarn() << "Dummy MethodClientBase is initialized. This class does not work.";
    }

    void deinit() override
    {
        utils::Logger::GetInstance().LogWarn() << "Dummy MethodClientBase deinitialized";
    }

    /**
     * @brief Implementation to get the E2E state machine state.
     * For non-serialized transfer, E2E is always disabled.
     * @return E2ESMState Always set to ara::com::e2e::SMState::kStateMDisabled.
     */
    E2ESMState GetE2EStateMachineState() const override
    {
        utils::Logger::GetInstance().LogWarn() << "Dummy MethodClientBase GetE2EStateMachineState";
        return E2ESMState::kStateMDisabled;
    }
};

} // namespace binding_dds
} // namespace com

#endif // COM_BINDING_DDS_METHODCLIENTBASE_HPP
