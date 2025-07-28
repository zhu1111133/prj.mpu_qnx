//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018-2022 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      tests/VRTE_UT/mocks/ara/runtime.h
/// @brief     Stub implementation of Runtime class
/// @copyright Robert Bosch GmbH 2018-2022
/// @author    VRTE StM Team
//
//=======================================================================================================================================================

#ifndef MOCK_ARA_RUNTIME_HPP_INCLUDED
#define MOCK_ARA_RUNTIME_HPP_INCLUDED

#include "ara/runtime.h"
#include "bosch/vrte/stm/mock_base.hpp"
#include <string>

namespace ara
{

class MockRuntime
{
public:
    MOCK_METHOD1(GetInstance, Runtime&(const std::string&));
};

MockRuntime* g_RuntimePtr = nullptr;

CREATE_MOCK_INSTANCE(MockRuntime, g_RuntimePtr);

Runtime& Runtime::GetInstance(const std::string& f_name)
{
    return g_RuntimePtr->GetInstance(f_name);
}

}  // namespace ara

#endif  // MOCK_ARA_RUNTIME_HPP_INCLUDED
