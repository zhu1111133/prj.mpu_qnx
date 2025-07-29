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
/// @file   Mock_ILoaderRegistrar.hpp
/// @brief  Definition of class Mock_ILoaderRegistrar
//=============================================================================

#ifndef _MOCK_ILOADERREGISTRAR_HPP_
#define _MOCK_ILOADERREGISTRAR_HPP_

#include "gmock/gmock.h"

#include "ldr/ILoaderRegistrar.hpp"

namespace exm {
namespace testing {

class Mock_ILoaderRegistrar : public ldr::ILoaderRegistrar
{
public:
    MOCK_METHOD1(FuncGroup_GetOrCreate, FuncGroupId(const char* FG_name));
    MOCK_METHOD2(FuncGroupState_GetOrCreate, FuncGroupStateId(const char* FGState_name, FuncGroupId ReferencedFG_name));
    MOCK_METHOD1( GetFuncGroupId, FuncGroupId(const char* const functionGroup));
    MOCK_METHOD2( GetFuncGroupStateId, FuncGroupStateId(FuncGroupId funcGroupId, const char* const funcGroupState));
    MOCK_METHOD1(ResourceGroup_GetOrCreate, ResourceGroupId(const char* ResGrp_name));
    MOCK_METHOD3(ResourceGroup_SetBudget, StdReturnType(ResourceGroupId rgid, uint8_t min_guarantee, uint8_t max_budget));
    MOCK_METHOD1(ResourceGroup_SetWindowSize, StdReturnType(uint16_t windowSize));
    MOCK_METHOD0(getNewInstance, ldr::InstanceIf*());
    MOCK_METHOD2(getNewInstance, ldr::InstanceIf*(const char* name_, const char* path_));
    MOCK_METHOD1(registerInstance, int32_t(ldr::InstanceIf *inst));
    MOCK_METHOD0(getFdGuard, utils::IMutex&());
    MOCK_METHOD1( GetAppInstanceByName, ldr::InstanceIf*(const char* name));
    MOCK_METHOD1( GetAppInstanceById, ldr::InstanceIf*(const ldr::id_t id));
};

}} // namespaces

#endif /* header include protection */
