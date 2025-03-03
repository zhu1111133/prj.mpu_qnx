//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018-2022 by DENSO Corporation. All rights reserved.
//
// This file is property of DENSO Corporation. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      include/bosch/vrte/stm/nm/networkmanagerproject.hpp
/// @brief     Network management subcomponent header file
/// @copyright DENSO Corporation 2018-2022
/// @author    VRTE StM Team
//
//=============================================================================

#ifndef BOSCH_VRTE_STM_NM_NETWORKMANAGERPROJECT_HPP_INCLUDED
#define BOSCH_VRTE_STM_NM_NETWORKMANAGERPROJECT_HPP_INCLUDED

#include "bosch/vrte/stm/ecucfg/configmanagerproject.hpp"
#include "bosch/vrte/stm/ecucfg/nmconfig.hpp"
#include "bosch/vrte/stm/nm/networkmanager.hpp"

namespace bosch
{
namespace vrte
{
namespace stm
{
namespace eh
{
// Forward declaration of eh interface, header is in cpp
class CIEventHandler;
}  // namespace eh
namespace nm
{

class CNetworkManagerProject : public CNetworkManager
{
public:
    /// @brief          CNetworkManagerProject constructor
    ///
    /// @param f_eh                     Event handler reference
    /// @param f_ecucfg                 Reference to ConfigManager
    /// @param f_subsystemName          Unique name of the STM subsystem
    CNetworkManagerProject(eh::CIEventHandler&            f_eh,
                           ecucfg::CConfigManagerProject& f_ecucfg,
                           const std::string&             f_subsystemName);

    /// @brief          Called to destroy the CNetworkManagerProject object
    ~CNetworkManagerProject() override;

protected:
    /// @brief Handle project-specific events
    ///
    /// @param [in] f_event: Received event
    /// @param [in] f_data:  Optional string data
    void handleEvent(uint64_t f_event, const std::string& f_data = std::string()) override;

    std::string                    m_currentNetworkStatus;
    std::string                    m_previousFunctionGroup;
    ecucfg::CConfigManagerProject& m_ecucfg;
    /// @brief CNMConfig object
    std::shared_ptr<ecucfg::CNMConfig> m_configStorage;
};

}  // namespace nm
}  // namespace stm
}  // namespace vrte
}  // namespace bosch

#endif  // BOSCH_VRTE_STM_NM_NETWORKMANAGERPROJECT_HPP_INCLUDED
