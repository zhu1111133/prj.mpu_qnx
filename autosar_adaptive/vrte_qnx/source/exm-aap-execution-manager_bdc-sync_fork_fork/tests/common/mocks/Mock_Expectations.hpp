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
/// @file      Mock_Expectations.hpp
/// @brief     Mock for the xxx class
/// @author    Denis Gurita
//====================================================================================

#ifndef TEST_COMPONENT_PRD_MOCKS_MOCK_EXPECTATIONS_HPP_
#define TEST_COMPONENT_PRD_MOCKS_MOCK_EXPECTATIONS_HPP_

#include "utils/Expectations.hpp"
#include "gmock/gmock.h"

namespace exm
{
namespace testing
{

class Mock_Expectations : public utils::Expectations
{
public:
    MOCK_METHOD0(BroadcastOneCall, StdReturnType());
};

} // namespace testing
} // namespace exm

#endif
