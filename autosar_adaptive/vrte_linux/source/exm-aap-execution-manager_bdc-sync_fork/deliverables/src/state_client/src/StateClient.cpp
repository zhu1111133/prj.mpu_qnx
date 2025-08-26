//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file      StateClient.cpp
/// @brief     The stateClient implementation
/// @copyright Robert Bosch GmbH  2018
/// @author    baetz

#include "bosch/vrte/exm/StateClient.hpp"

#include "fgclt/FuncGroupClient.hpp"

namespace bosch
{
namespace vrte
{
namespace exm
{

::exm::FuncGroupClient stateClientImpl; ///< The stateClient implementation

StateClient::StateClient() noexcept
    : IStateClient(), impl(stateClientImpl)
{
    // Intentionally left empty.
}

StateClient::~StateClient() noexcept
{
    // Intentionally left empty.
}

StateClient::StateClient(const StateClient&)
    : IStateClient(),impl(stateClientImpl)
{
}

StateClient& StateClient::operator=(const StateClient&)
{
    // nothing to do, as impl would be already assigned to the intended value
    return *this;
}

StateClientResult StateClient::SetState(const char* const funcGroup, const char* const funcGroupState, IStateClientNotificator& notifier) noexcept
{
    return impl.SetState(funcGroup, funcGroupState, notifier);
}

StateClientResult StateClient::GetState(const char* const funcGroup, char* const funcGroupState, uint32_t funcGroupStateMaxSize, IStateClientNotificator& notifier) noexcept
{
    return impl.GetState(funcGroup, funcGroupState, funcGroupStateMaxSize, notifier);
}

StateClientResult StateClient::SetState(
    const TransitionRequests& request,
    IStateClientNotificator& notifier) noexcept
{
    return impl.SetState(request, notifier);
}

StateClientResult StateClient::GetState(const char* const funcGroup, char* const funcGroupState, uint32_t funcGroupStateMaxSize, IStateClientNotificator& notifier, uint32_t timeout) noexcept
{
    return impl.GetState(funcGroup, funcGroupState, funcGroupStateMaxSize, notifier, timeout);
}
StateClientResult StateClient::GetExecutionError(const char* const funcGroup,char* const process, uint32_t ProcessNameMaxSize, IStateClientNotificator& notifier) noexcept
{
    return impl.GetExecutionError(funcGroup, process, ProcessNameMaxSize, notifier);
}

} // namespace exm
}
}
