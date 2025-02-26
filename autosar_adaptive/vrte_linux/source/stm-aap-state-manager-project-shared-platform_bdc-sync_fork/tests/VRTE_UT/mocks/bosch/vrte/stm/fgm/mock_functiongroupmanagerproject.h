//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2023 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
//=============================================================================

#ifndef MOCK_FUNCTIONGROUPMANAGERPROJECT_H_INCLUDED
#define MOCK_FUNCTIONGROUPMANAGERPROJECT_H_INCLUDED

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include "bosch/vrte/stm/fgm/functiongroupmanagerproject.hpp"

#include "mock_base.h"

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
    MOCK_METHOD2(acceptEvent, void(const uint64_t f_event, const std::string& f_data));
    MOCK_METHOD0(run, void());
};

MockCFunctionGroupManagerProject* mockCFunctionGroupManagerProjectPtr = nullptr;

CFunctionGroupManagerProject::CFunctionGroupManagerProject(eh::CIEventHandler&             f_eh,
                                                           pluginmanager::CIPluginManager& f_pluginManager,
                                                           const ecucfg::CIConfigManager&  f_ecucfg,
                                                           const std::string&              f_subsystemName)
    : CFunctionGroupManager(f_eh, f_subsystemName)
    , m_pluginManager(f_pluginManager)
    , m_ecucfg(f_ecucfg)
{
}

CFunctionGroupManagerProject::~CFunctionGroupManagerProject() = default;

void CFunctionGroupManagerProject::handleEvent(uint64_t /*f_event*/, const std::string& /*f_data*/) {}

void CFunctionGroupManagerProject::run()
{
    mockCFunctionGroupManagerProjectPtr->run();
}

CREATE_MOCK_INSTANCE(MockCFunctionGroupManagerProject, mockCFunctionGroupManagerProjectPtr);

}  // namespace fgm
}  // namespace stm
}  // namespace vrte
}  // namespace bosch

#endif  // MOCK_FUNCTIONGROUPMANAGERPROJECT_H_INCLUDED
