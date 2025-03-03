//==============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
/// @copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//==============================================================================
#ifndef MOCKIPROCESSSTATECLIENT_HPP_INCLUDED
#define MOCKIPROCESSSTATECLIENT_HPP_INCLUDED

#include "gmock/gmock.h"
#include "xaap/exm/psc/IProcessStateClient.hpp"

namespace xaap
{
namespace exm
{
namespace psc
{

class MockIProcessStateClient : public IProcessStateClient
{
public:
    MockIProcessStateClient() noexcept : IProcessStateClient()
    {
    }

    virtual ~MockIProcessStateClient() = default;

    MOCK_METHOD((ara::core::Result<void>), Init, (), (const noexcept));
    MOCK_METHOD((bool), AnyProcessStateChanged, (), (noexcept));
    MOCK_METHOD((bool), QueuedPosixProcessesOverflow, (), (noexcept));
    MOCK_METHOD((ara::core::Result<xaap::exm::psc::PosixProcess>), GetNextChangedPosixProcess, (), (noexcept));
};

static MockIProcessStateClient* s_mockIProcessStateClient_p = new MockIProcessStateClient;

IProcessStateClient::IProcessStateClient() noexcept
{
}

ara::core::Result<void> IProcessStateClient::Init() const noexcept
{
    return s_mockIProcessStateClient_p->Init();
}

bool IProcessStateClient::AnyProcessStateChanged() noexcept
{
    return s_mockIProcessStateClient_p->AnyProcessStateChanged();
}

bool IProcessStateClient::QueuedPosixProcessesOverflow() noexcept
{
    return s_mockIProcessStateClient_p->QueuedPosixProcessesOverflow();
}

ara::core::Result<xaap::exm::psc::PosixProcess> IProcessStateClient::GetNextChangedPosixProcess() noexcept
{
    return s_mockIProcessStateClient_p->GetNextChangedPosixProcess();
}

}  // namespace psc
}  // namespace exm
}  // namespace xaap

#endif
