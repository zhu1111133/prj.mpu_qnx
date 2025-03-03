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
//
/// @file   Mock_ISpecialStateTransitionCheck.hpp
/// @brief  Mocking ISpecialStateTransitionCheck class
//====================================================================================

#ifndef _MOCK_ISpecialStateTransitionCheck_HPP_
#define _MOCK_ISpecialStateTransitionCheck_HPP_

#include "msm/ISpecialStateTransitionCheck.hpp"
#include "gmock/gmock.h"

namespace exm
{
namespace testing
{

class Mock_ISpecialStateTransitionCheck : public msm::ISpecialStateTransitionCheck
{
public:
    MOCK_METHOD2(CheckTransition, msm::SpecialAction(const FuncGroupId& fgid, const FuncGroupStateId& fgsid));
};

} // namespace testing
} // namespace exm

#endif
