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
/// @file      Mock_IFuncGroup.hpp
/// @brief     Declaration/Definition of Mock_IFuncGroup
/// @author    baetz
//====================================================================================
#ifndef MOCK_IFUNCGROUP_HPP_
#define MOCK_IFUNCGROUP_HPP_

#include "fgm/IFuncGroup.hpp"
#include "gmock/gmock.h"

namespace exm
{

namespace testing
{

class Mock_IFuncGroup : public IFuncGroup
{
public:
    MOCK_METHOD3(SetState, StdReturnType(const FuncGroupId& group, const FuncGroupStateId& state, IFuncGroupNotificator& callback));
    MOCK_METHOD2(GetState, StdReturnType(const FuncGroupId& group, FuncGroupStateId* const state));
    MOCK_METHOD2(GetExecutionError, StdReturnType(const FuncGroupId& group, AppInstId& processId));
    MOCK_METHOD2(GetMachineFGStartupErrorCause, StdReturnType(FuncGroupId group, ::bosch::vrte::exm::StateClientResult& cause));
    MOCK_METHOD2(SetMachineFGStartupResult, StdReturnType(FuncGroupId group, ::bosch::vrte::exm::StateClientResult cause));
    MOCK_METHOD3(
            SetAppPropertiesAccessor,
            StdReturnType(
                    apl::IAppInstPropertiesAccessor& processAccessor,
                    const FuncGroupId funcGroupId,
                    fga::IFuncGroupUniqueIdTranslator& translator));
};

} // namespace testing

} // namespace exm

#endif // MOCK_IFUNCGROUP_HPP_
