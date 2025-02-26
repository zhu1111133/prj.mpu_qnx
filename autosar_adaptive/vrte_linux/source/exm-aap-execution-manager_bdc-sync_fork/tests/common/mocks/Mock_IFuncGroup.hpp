//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
/// @copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
/// @file      Mock_IFuncGroup.hpp
/// @brief     Declaration/Definition of Mock_IFuncGroup
/// @author    baetz
//=============================================================================
#ifndef MOCK_IFUNCGROUP_HPP_
#define MOCK_IFUNCGROUP_HPP_


#include "fgm/IFuncGroup.hpp"
#include "gmock/gmock.h"

namespace exm {

namespace testing {

class Mock_IFuncGroup : public IFuncGroup
{
public:
    MOCK_METHOD3(SetState, StdReturnType(const FuncGroupId &group, const FuncGroupStateId &state, IFuncGroupNotificator& callback));
    MOCK_METHOD2(GetState, StdReturnType(const FuncGroupId &group, FuncGroupStateId* const state));
    MOCK_METHOD2(GetExecutionError, StdReturnType(const FuncGroupId &group, AppInstId &processId));
    MOCK_METHOD2(GetMachineFGStartupErrorCause, StdReturnType(FuncGroupId group, ::bosch::vrte::exm::StateClientResult& cause));
    MOCK_METHOD2(SetMachineFGStartupResult, StdReturnType( FuncGroupId group, ::bosch::vrte::exm::StateClientResult cause));
};


}  // namespace testing

}  // namespace exm





#endif // MOCK_IFUNCGROUP_HPP_
