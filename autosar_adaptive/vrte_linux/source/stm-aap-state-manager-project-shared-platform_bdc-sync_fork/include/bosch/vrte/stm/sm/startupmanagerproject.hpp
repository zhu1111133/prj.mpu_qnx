//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018-2021 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      include/bosch/vrte/stm/sm/startupmanagerproject.hpp
/// @brief     The header file of class CStartupManagerProject
/// @copyright Robert Bosch GmbH 2018-2021
/// @author    VRTE StM Team
//
//=============================================================================

#ifndef BOSCH_VRTE_STM_SM_STARTUPMANAGERPROJECT_HPP_INCLUDED
#define BOSCH_VRTE_STM_SM_STARTUPMANAGERPROJECT_HPP_INCLUDED

#include "bosch/vrte/stm/sm/startupmanager.hpp"

namespace bosch
{
namespace vrte
{
namespace stm
{
namespace persistency
{
class CIPersistencyHandler;
}

namespace sm
{

class CStartupManagerProject : public CStartupManager
{
public:
    CStartupManagerProject(eh::CIEventHandler&                f_eh,
                           persistency::CIPersistencyHandler& f_persistency,
                           const std::string&                 f_subsystemName,
                           std::chrono::milliseconds          f_eventLoopPushTimeout = std::chrono::seconds(10));
    ~CStartupManagerProject() override;

protected:
    void configureStartupFG();
    void handleEvent(uint64_t f_event, const std::string& f_data) override;

    persistency::CIPersistencyHandler& m_persistency;
};

}  // namespace sm
}  // namespace stm
}  // namespace vrte
}  // namespace bosch

#endif /* BOSCH_VRTE_STM_SM_STARTUPMANAGERPROJECT_HPP_INCLUDED */
