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

#ifndef MOCK_STARTUPMANAGERPROJECT_H_INCLUDED
#define MOCK_STARTUPMANAGERPROJECT_H_INCLUDED

#include "bosch/vrte/stm/sm/startupmanagerproject.hpp"

namespace bosch
{
namespace vrte
{
namespace stm
{
namespace sm
{

/// @brief: Mock implementation of sm::CStartupManagerProject
CStartupManagerProject::CStartupManagerProject(eh::CIEventHandler&                f_eh,
                                               persistency::CIPersistencyHandler& f_persistency,
                                               const std::string&                 f_subsystemName,
                                               std::chrono::milliseconds          f_eventLoopPushTimeout)
    : CStartupManager(f_eh, f_subsystemName, f_eventLoopPushTimeout)
    , m_persistency(f_persistency)
{
}

void CStartupManagerProject::handleEvent(uint64_t /*f_event*/, const std::string& /*f_data*/) {}

CStartupManagerProject::~CStartupManagerProject() = default;

}  // namespace sm
}  // namespace stm
}  // namespace vrte
}  // namespace bosch

#endif  // MOCK_STARTUPMANAGERPROJECT_H_INCLUDED
