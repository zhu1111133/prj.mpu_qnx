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
#ifndef MOCKPROCESSSTATECLIENT_HPP_INCLUDED
#define MOCKPROCESSSTATECLIENT_HPP_INCLUDED

#include "exm/psc/ProcessStateClient.hpp"
#include "gmock/gmock.h"
#include "posix/MockSharedMemoryLibrary.h"

namespace exm
{
namespace psc
{

class MockProcessStateClient : public ProcessStateClient
{
public:
    MockProcessStateClient() noexcept : ProcessStateClient()
    {
    }

    virtual ~MockProcessStateClient() = default;

    MOCK_METHOD((ara::core::Result<void>), Init, (), (noexcept));
    MOCK_METHOD((ara::core::Result<ara::core::Optional<exm::psc::PosixProcess>>), GetNextChangedPosixProcess, (),
                (noexcept));
};

static MockProcessStateClient* s_mockProcessStateClient_p = new MockProcessStateClient;

ProcessStateClient::ProcessStateClient() noexcept
{
}

ProcessStateClient::~ProcessStateClient() noexcept
{
}

ara::core::Result<void> ProcessStateClient::Init() noexcept
{
    return s_mockProcessStateClient_p->Init();
}

ara::core::Result<ara::core::Optional<exm::psc::PosixProcess>> ProcessStateClient::GetNextChangedPosixProcess() noexcept
{
    return s_mockProcessStateClient_p->GetNextChangedPosixProcess();
}

}  // namespace psc
}  // namespace exm

#endif
