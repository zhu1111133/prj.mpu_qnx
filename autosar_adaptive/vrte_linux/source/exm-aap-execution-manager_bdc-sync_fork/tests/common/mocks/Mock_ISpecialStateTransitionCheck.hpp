//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
/// @copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file   Mock_ISpecialStateTransitionCheck.hpp
/// @brief  Mocking ISpecialStateTransitionCheck class
//=============================================================================


#ifndef _MOCK_ISpecialStateTransitionCheck_HPP_
#define _MOCK_ISpecialStateTransitionCheck_HPP_

#include "msm/ISpecialStateTransitionCheck.hpp"
#include "gmock/gmock.h"

namespace exm {
namespace testing {

class Mock_ISpecialStateTransitionCheck : public msm::ISpecialStateTransitionCheck {
public:
    MOCK_METHOD2(CheckTransition, msm::SpecialAction(const FuncGroupId& fgid, const FuncGroupStateId& fgsid));
};

}}


#endif
