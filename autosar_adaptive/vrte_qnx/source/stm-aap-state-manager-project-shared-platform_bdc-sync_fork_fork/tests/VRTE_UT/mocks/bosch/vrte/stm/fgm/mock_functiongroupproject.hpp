//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018-2024 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      tests/VRTE_UT/mocks/bosch/vrte/stm/fgm/mock_functiongroupproject.hpp
/// @brief     Mock for class "CFunctionGroupProject"
/// @copyright Robert Bosch GmbH 2018-2024
/// @author    VRTE StM Team
//
//=============================================================================

#ifndef MOCK_FUNCTIONGROUPPROJECT_HPP_INCLUDED
#define MOCK_FUNCTIONGROUPPROJECT_HPP_INCLUDED

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include "bosch/vrte/stm/fgm/functiongroupproject.hpp"
#include "bosch/vrte/stm/fgm/mock_functiongroup.hpp"

namespace bosch
{
namespace vrte
{
namespace stm
{
namespace fgm
{

/// @brief: Mock implementation of fgm::CFunctionGroupProject
class MockCFunctionGroupProject
{
public:
    MOCK_METHOD1(setState, void(const bosch::vrte::stm::String&));
    std::function<void(const ara::exec::ExecutionErrorEvent&)> m_undefinedStateCallback;
    MOCK_METHOD0(stopEventHandling, void());
};

MockCFunctionGroupProject* mockCFunctionGroupProjectPtr = nullptr;

CFunctionGroupProject ::CFunctionGroupProject(
    const String& f_fgName,
    const String& /*f_fgARPath*/,
    const String& /*f_initstate*/,
    eh::CIEventHandler&          f_eh,
    fgm::CIFunctionGroupManager& f_fgm,
    std::shared_ptr<ara::exec::IStateClient> /*f_client*/,
    std::function<void(const ara::exec::ExecutionErrorEvent&)> f_undefinedStateCallback)
    : CFunctionGroup(f_fgName, f_eh, f_fgm)
{
    mockCFunctionGroupProjectPtr->m_undefinedStateCallback = f_undefinedStateCallback;
}

CFunctionGroupProject::~CFunctionGroupProject() {}

void CFunctionGroupProject::setState(const bosch::vrte::stm::String& f_state)
{
    mockCFunctionGroupProjectPtr->setState(f_state);
}

void CFunctionGroupProject::stopEventHandling()
{
    mockCFunctionGroupProjectPtr->stopEventHandling();
}

void CFunctionGroupProject::handleEvent(uint64_t /*f_event*/, const bosch::vrte::stm::String& /*f_data*/)
{
    // protected method can never be called
}

CREATE_MOCK_INSTANCE(MockCFunctionGroupProject, mockCFunctionGroupProjectPtr);

}  // namespace fgm
}  // namespace stm
}  // namespace vrte
}  // namespace bosch

#endif  // MOCK_FUNCTIONGROUPPROJECT_HPP_INCLUDED
