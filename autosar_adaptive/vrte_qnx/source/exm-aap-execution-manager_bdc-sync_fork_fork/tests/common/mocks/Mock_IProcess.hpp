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
/// @file      Mock_IProcess.hpp
/// @brief     Mock for the IProcess class
/// @author    Denis Gurita
//====================================================================================

#ifndef TEST_COMPONENT_PRD_MOCKS_MOCK_IPROCESS_HPP_
#define TEST_COMPONENT_PRD_MOCKS_MOCK_IPROCESS_HPP_

#include "gmock/gmock.h"

#include "apl/IProcess.hpp"

namespace exm
{
namespace testing
{

class Mock_IProcess : public apl::IProcess
{
public:
    MOCK_METHOD1(running, void(const AppInstId appid));
    MOCK_METHOD1(terminating, void(const AppInstId appid));
    MOCK_METHOD3(terminated, void(AppInstId appid, apl::IProcess::AppTermState status, const siginfo_t* const errorinfo));
    MOCK_METHOD1(GetApplicationState, uint8_t(const AppInstId appid));
};

} // namespace testing
} // namespace exm

#endif
