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
/// @file      tests/VRTE_UT/mocks/bosch/vrte/stm/fgm/mock_functiongroupmanagerproject.hpp
/// @brief     Mock for class "CFunctionGroupManager"
/// @copyright Robert Bosch GmbH 2018-2024
/// @author    VRTE StM Team
//
//=============================================================================

#ifndef MOCK_FUNCTIONGROUPMANAGERPROJECT_HPP_INCLUDED
#define MOCK_FUNCTIONGROUPMANAGERPROJECT_HPP_INCLUDED

#include "bosch/vrte/stm/mock_base.hpp"

#include "bosch/vrte/stm/fgm/functiongroupmanagerproject.hpp"

namespace bosch
{
namespace vrte
{
namespace stm
{
namespace fgm
{

/// @brief: Mock implementation of fgm::CFunctionGroupManagerProject
class MockCFunctionGroupManagerProject
{
public:
    MOCK_METHOD2(acceptEvent, void(const uint64_t f_event, const bosch::vrte::stm::String& f_data));
    MOCK_METHOD0(run, void());
    MOCK_METHOD1(setReceivedShutdownFlagCallback, void(std::function<void(bool)> f_function));
};

MockCFunctionGroupManagerProject* mockCFunctionGroupManagerProjectPtr = nullptr;

CFunctionGroupManagerProject::CFunctionGroupManagerProject(eh::CIEventHandler&            f_eh,
                                                           const ecucfg::CIConfigManager& f_ecucfg,
                                                           const String&                  f_subsystemName)
    : CFunctionGroupManager(f_eh, f_subsystemName)
    , m_ecucfg(f_ecucfg)
{
}

CFunctionGroupManagerProject::~CFunctionGroupManagerProject() = default;

void CFunctionGroupManagerProject::handleEvent(uint64_t /*f_event*/, const bosch::vrte::stm::String& /*f_data*/) {}

void CFunctionGroupManagerProject::run()
{
    mockCFunctionGroupManagerProjectPtr->run();
}

void CFunctionGroupManagerProject::setReceivedShutdownFlagCallback(std::function<void(bool)> f_function)
{
    mockCFunctionGroupManagerProjectPtr->setReceivedShutdownFlagCallback(f_function);
}

CREATE_MOCK_INSTANCE(MockCFunctionGroupManagerProject, mockCFunctionGroupManagerProjectPtr);

}  // namespace fgm
}  // namespace stm
}  // namespace vrte
}  // namespace bosch

#endif  // MOCK_FUNCTIONGROUPMANAGERPROJECT_HPP_INCLUDED
