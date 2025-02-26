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
/// @file   Mock_IFunctionDependencies.hpp
/// @brief  Definition of class Mock_IFunctionDependencies
/// @author PinTeam: Streanga Sarmis-Stefan
//=============================================================================

#ifndef _MOCK_IFUNCTIONDEPENDENCIES_HPP_
#define _MOCK_IFUNCTIONDEPENDENCIES_HPP_

#include "gmock/gmock.h"

#include "cfgldr/IFunctionDependencies.hpp"

namespace exm {
namespace testing {

class Mock_IFunctionDependencies : public cfgldr::IFunctionDependencies
{
public:
    MOCK_METHOD(StdReturnType, GetListOfFuncGroupIds, (FuncGroupId* const f_pFuncGroupIdList,
                        uint32_t* f_pFuncGroupIdListSize,
                        const uint32_t f_funcGroupIdListMaxSize));

    MOCK_METHOD1(FuncGroup_GetOrCreate, FuncGroupId(const char* FG_name));
    MOCK_METHOD2(FuncGroupState_GetOrCreate, FuncGroupStateId(const char* FGState_name, FuncGroupId ReferencedFG_name));
    MOCK_METHOD1(FuncGroup_Remove, StdReturnType(const char* FG_name));
    MOCK_METHOD2(FuncGroupState_Remove, StdReturnType(const char* FGState_name, FuncGroupId ReferencedFG_name));

    MOCK_METHOD2( GetFuncGroup, StdReturnType(FuncGroupId funcGroupId, fga::FuncGroupName& funcGroupName));
    MOCK_METHOD1( GetFuncGroupId, FuncGroupId(const char* const functionGroup));
    MOCK_METHOD2( GetFuncGroupStateId, FuncGroupStateId(FuncGroupId funcGroupId, const char* const funcGroupState));
    MOCK_METHOD3(GetFuncGroupState, StdReturnType(FuncGroupId funcGroupId, FuncGroupStateId funcGroupStateId, fga::FuncGroupStateName& funcGroupState));

    MOCK_METHOD0(getNewInstance, ldr::InstanceIf*());
    MOCK_METHOD2(getNewInstance, ldr::InstanceIf*(const char* name_, const char* path_));

    MOCK_METHOD1(registerInstance, int32_t(ldr::InstanceIf *inst));
    MOCK_METHOD1(unregisterInstance, int32_t(ldr::InstanceIf *inst));

    MOCK_METHOD1( GetAppInstanceByName, ldr::InstanceIf*(const char* name));
    MOCK_METHOD1( GetAppInstanceById, ldr::InstanceIf*(const ldr::id_t id));
    MOCK_METHOD1( GetFullListOfApps, StdReturnType(AppInstIds& appInstIds));

    MOCK_METHOD(StdReturnType, GetListOfFuncGroupStateIds, (FuncGroupId f_funcGroupId, FuncGroupStateId* f_pFuncGroupStateIdList, uint32_t* f_pFuncGroupStateIdListSize, uint32_t f_funcGroupStateIdListMaxSize), (override));
    MOCK_METHOD2(UnlinkApplicationsFromState, StdReturnType(FuncGroupId funcgroupId, FuncGroupStateId funcGroupStateId));

    MOCK_METHOD0(GetFlatcfgUtils, cfgldr::FlatCfgUtils&());

    MOCK_METHOD1(GetAppIDByName, AppInstId(const char* name));
    MOCK_METHOD0(GetProcessDataBaseProvider, pdbp::ProcessDataBaseProvider&());
};

}} // namespaces

#endif /* header include protection */
