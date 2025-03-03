//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
//=============================================================================

#ifndef MOCK_FUNCTIONGROUP_H_INCLUDED
#define MOCK_FUNCTIONGROUP_H_INCLUDED

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include "bosch/vrte/stm/fgm/functiongroup.hpp"

#include "mock_base.h"

namespace bosch
{
namespace vrte
{
namespace stm
{
namespace fgm
{

/// @brief: Mock implementation of fgm::CFunctionGroupManager
class MockCFunctionGroup
{
public:
    MOCK_METHOD0(getName, const std::string&());
    MOCK_METHOD2(acceptEvent, void(const uint64_t f_event, const std::string& f_data));
};

MockCFunctionGroup* mockCFunctionGroupPtr = nullptr;

CFunctionGroup::CFunctionGroup(const std::string&              f_name,
                               const std::string&              f_pluginName,
                               eh::CIEventHandler&             f_eh,
                               pluginmanager::CIPluginManager& f_pluginManager,
                               CIFunctionGroupManager&         f_fgm)
    : m_name(f_name)
    , m_pluginName(f_pluginName)
    , m_eh(f_eh)
    , m_pluginManager(f_pluginManager)
    , m_fgm(f_fgm)
{
}

CFunctionGroup::~CFunctionGroup() {}

const std::string& CFunctionGroup::getName() const
{
    return mockCFunctionGroupPtr->getName();
}

void CFunctionGroup::acceptEvent(const uint64_t f_event, const std::string& f_data)
{
    mockCFunctionGroupPtr->acceptEvent(f_event, f_data);
}

CREATE_MOCK_INSTANCE(MockCFunctionGroup, mockCFunctionGroupPtr);

}  // namespace fgm
}  // namespace stm
}  // namespace vrte
}  // namespace bosch

#endif  // MOCK_FUNCTIONGROUP_H_INCLUDED
