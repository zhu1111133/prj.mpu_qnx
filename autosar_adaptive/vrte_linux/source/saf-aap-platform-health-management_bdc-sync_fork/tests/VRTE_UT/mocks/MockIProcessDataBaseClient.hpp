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
#ifndef MOCKIPROCESSDATABASECLIENT_HPP_INCLUDED
#define MOCKIPROCESSDATABASECLIENT_HPP_INCLUDED

#include "gmock/gmock.h"
#include "xaap/exm/psc/IProcessDataBaseClient.hpp"

namespace xaap
{
namespace exm
{
namespace psc
{

class MockIProcessDataBaseClient : public IProcessDataBaseClient
{
public:
    MockIProcessDataBaseClient() noexcept : IProcessDataBaseClient()
    {
    }

    virtual ~MockIProcessDataBaseClient() = default;

    MOCK_METHOD((ara::core::Result<void>), Init, (), (const noexcept));
    MOCK_METHOD((ara::core::Vector<int16_t>), GetFunctionGroupStateIdsByNames,
                (const ara::core::Vector<ara::core::String>& f_listFgStateNames), (noexcept));
    MOCK_METHOD((ara::core::Vector<int16_t>), GetProcessIdsByNames,
                (const ara::core::Vector<ara::core::String>& f_listProcessNames), (noexcept));
    MOCK_METHOD((int16_t), GetIdByProcess, (const ara::core::String& f_processPath), (noexcept));
};

static MockIProcessDataBaseClient* s_mockIProcessDataBaseClient_p = new MockIProcessDataBaseClient;

IProcessDataBaseClient::IProcessDataBaseClient() noexcept
{
}

ara::core::Result<void> IProcessDataBaseClient::Init() const noexcept
{
    return s_mockIProcessDataBaseClient_p->Init();
}

ara::core::Vector<int16_t> IProcessDataBaseClient::GetFunctionGroupStateIdsByNames(
    const ara::core::Vector<ara::core::String>& f_listFgStateNames) noexcept
{
    return s_mockIProcessDataBaseClient_p->GetFunctionGroupStateIdsByNames(f_listFgStateNames);
}

ara::core::Vector<int16_t> IProcessDataBaseClient::GetProcessIdsByNames(
    const ara::core::Vector<ara::core::String>& f_listProcessNames) noexcept
{
    return s_mockIProcessDataBaseClient_p->GetProcessIdsByNames(f_listProcessNames);
}

int16_t IProcessDataBaseClient::GetIdByProcess(const ara::core::String& f_processPath) noexcept
{
    return s_mockIProcessDataBaseClient_p->GetIdByProcess(f_processPath);
}

}  // namespace psc
}  // namespace exm
}  // namespace xaap

#endif
