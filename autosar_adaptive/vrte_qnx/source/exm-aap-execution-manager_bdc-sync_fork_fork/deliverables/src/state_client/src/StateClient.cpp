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

/// @file      StateClient.cpp
/// @brief     The stateClient implementation
/// @copyright 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation
/// @author    baetz

#include "bosch/vrte/exm/StateClient.hpp"

#include "fgclt/FuncGroupClient.hpp"

namespace bosch
{
namespace vrte
{
namespace exm
{

/* RULECHECKER_comment(1, 1, check_static_object_dynamic_initialization, "This implementation is safe because it does not depend on the order in which constructors and initializers are called.", true); */
::exm::FuncGroupClient stateClientImpl; ///< The stateClient implementation

StateClient::StateClient() noexcept : IStateClient(), impl(stateClientImpl)
{
    // Intentionally left empty.
}

StateClient::~StateClient() noexcept = default;

StateClient::StateClient(const StateClient&) : IStateClient(), impl(stateClientImpl) {}

StateClientResult
StateClient::SetState(const char* const funcGroup, const char* const funcGroupState, IStateClientNotificator& notifier) noexcept
{
    // coverity[autosar_cpp14_a15_5_2_violation] std::abort() is called in pipc_sa functions. It will be fix by COM team #59996.
    return impl.SetState(funcGroup, funcGroupState, notifier);
}

/* RULECHECKER_comment(1, 1, check_max_parameters, "It doesn't make sense to combine a parameter into struct types.", true) */
StateClientResult StateClient::GetState(
        const char* const funcGroup, char* const funcGroupState, uint32_t funcGroupStateMaxSize, IStateClientNotificator& notifier) noexcept
{
    // coverity[autosar_cpp14_a15_5_2_violation] std::abort() is called in pipc_sa functions. It will be fix by COM team #59996.
    return impl.GetState(funcGroup, funcGroupState, funcGroupStateMaxSize, notifier);
}

StateClientResult StateClient::SetState(const TransitionRequests& request, IStateClientNotificator& notifier) noexcept
{
    // coverity[autosar_cpp14_a15_5_2_violation] std::abort() is called in pipc_sa functions. It will be fix by COM team #59996.
    return impl.SetState(request, notifier);
}

/* RULECHECKER_comment(1, 1, check_max_parameters, "It doesn't make sense to combine a parameter into struct types.", true) */
StateClientResult StateClient::GetState(
        const char* const funcGroup,
        char* const funcGroupState,
        uint32_t funcGroupStateMaxSize,
        IStateClientNotificator& notifier,
        uint32_t timeout) noexcept
{
    // coverity[autosar_cpp14_a15_5_2_violation] std::abort() is called in pipc_sa functions. It will be fix by COM team #59996.
    return impl.GetState(funcGroup, funcGroupState, funcGroupStateMaxSize, notifier, timeout);
}
/* RULECHECKER_comment(1, 1, check_max_parameters, "It doesn't make sense to combine a parameter into struct types.", true) */
StateClientResult StateClient::GetExecutionError(
        const char* const funcGroup, char* const process, uint32_t ProcessNameMaxSize, IStateClientNotificator& notifier) noexcept
{
    // coverity[autosar_cpp14_a15_5_2_violation] std::abort() is called in pipc_sa functions. It will be fix by COM team #59996.
    return impl.GetExecutionError(funcGroup, process, ProcessNameMaxSize, notifier);
}

} // namespace exm
} // namespace vrte
} // namespace bosch
