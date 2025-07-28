//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// \copyright (c) 2023-2024, Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================
#ifndef MOCKPROCESSDATABASECLIENT_HPP_INCLUDED
#define MOCKPROCESSDATABASECLIENT_HPP_INCLUDED

#include "exm/psc/ProcessDataBaseClient.hpp"
#include "gmock/gmock.h"
#include "posix/MockSharedMemoryLibrary.h"

namespace exm
{
namespace psc
{

class MockProcessDataBaseClient : public ProcessDataBaseClient
{
public:
    MockProcessDataBaseClient() noexcept : ProcessDataBaseClient()
    {
    }

    virtual ~MockProcessDataBaseClient() = default;

    MOCK_METHOD((ara::core::Result<void>), Init, (), (noexcept));
    MOCK_METHOD((ara::core::Result<ara::core::Vector<int16_t>>), GetFunctionGroupStateIdsByNames,
                (ara::core::Vector<ara::core::String> & f_listFgStateNames), (noexcept));
    MOCK_METHOD((ara::core::Result<ara::core::Vector<int16_t>>), GetProcessIdsByNames,
                (ara::core::Vector<ara::core::String> & f_listProcessNames), (noexcept));
    MOCK_METHOD((ara::core::Result<int16_t>), GetIdByProcess, (const ara::core::String& f_processPath), (noexcept));
};

static MockProcessDataBaseClient* s_mockProcessDataBaseClient_p = new MockProcessDataBaseClient;

ProcessDataBaseClient::ProcessDataBaseClient() noexcept
{
}

ProcessDataBaseClient::~ProcessDataBaseClient() noexcept
{
}

ara::core::Result<void> ProcessDataBaseClient::Init() noexcept
{
    return s_mockProcessDataBaseClient_p->Init();
}

ara::core::Result<ara::core::Vector<int16_t>> ProcessDataBaseClient::GetFunctionGroupStateIdsByNames(
    ara::core::Vector<ara::core::String>& f_listFgStateNames) noexcept
{
    return s_mockProcessDataBaseClient_p->GetFunctionGroupStateIdsByNames(f_listFgStateNames);
}

ara::core::Result<ara::core::Vector<int16_t>> ProcessDataBaseClient::GetProcessIdsByNames(
    ara::core::Vector<ara::core::String>& f_listProcessNames) noexcept
{
    return s_mockProcessDataBaseClient_p->GetProcessIdsByNames(f_listProcessNames);
}

ara::core::Result<int16_t> ProcessDataBaseClient::GetIdByProcess(const ara::core::String& f_processPath) noexcept
{
    return s_mockProcessDataBaseClient_p->GetIdByProcess(f_processPath);
}

}  // namespace psc
}  // namespace exm

#endif
