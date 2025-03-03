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
/// @file      Mock_IExecInfo.hpp
/// @brief     Mock for the IExecInfo class
/// @author    Denis Gurita
//====================================================================================

#ifndef TEST_COMPONENT_PRD_MOCKS_MOCK_IEXECINFO_HPP_
#define TEST_COMPONENT_PRD_MOCKS_MOCK_IEXECINFO_HPP_

#include "prd_base/IExecInfo.hpp"
#include "gmock/gmock.h"

namespace exm
{
namespace testing
{

class Mock_IExecInfo : public prd::IExecInfo
{
public:
    MOCK_METHOD0(getMutex, utils::Mutex&());
    MOCK_METHOD1(getAppId, AppInstId(pid_t pid));
    MOCK_METHOD2(getPid, StdReturnType(AppInstId appId, pid_t& pid));
    MOCK_METHOD2(setPidUnsafe, StdReturnType(AppInstId appId, pid_t pid));
    MOCK_METHOD1(resetPid, StdReturnType(AppInstId appId));
};
} // namespace testing
} // namespace exm

#endif
