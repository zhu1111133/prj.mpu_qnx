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
/// @file      Mock_ILoaderControl.hpp
/// @brief     Mock for the ILoaderControl. class
/// @author    Denis Gurita
//====================================================================================

#ifndef MOCK_ILOADERCONTROL_HPP_
#define MOCK_ILOADERCONTROL_HPP_

#include "ldr/ILoaderControl.hpp"
#include "gmock/gmock.h"

namespace exm
{
namespace testing
{

class Mock_ILoaderControl : public ldr::ILoaderControl
{
public:
    MOCK_METHOD1(start, StdReturnType(ldr::ILoaderRegistrar&));
    MOCK_METHOD0(join, StdReturnType());
    MOCK_METHOD0(cancel, StdReturnType());
    MOCK_METHOD2(get_em_sched, StdReturnType(Integer& sch_policy, sched_param& sch_param));
    MOCK_METHOD0(getISecurityPolicy, utils::ISecurityPolicy*());
};

} // namespace testing
} // namespace exm

#endif
