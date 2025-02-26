//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2022 by DENSO Corporation. All rights reserved.
//
// This file is property of DENSO Corporation. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      tests/VRTE_UT/mocks/local/mock_networkmanagerproject.h
/// @brief     Mock implementation of nm::CNetworkManagerProject
/// @copyright DENSO Corporation 2018-2022
/// @author    VRTE StM Team
//
//=============================================================================

#ifndef MOCK_NETWORKMANAGERPROJECT_H_INCLUDED
#define MOCK_NETWORKMANAGERPROJECT_H_INCLUDED

#include "bosch/vrte/stm/nm/networkmanagerproject.hpp"

namespace bosch
{
namespace vrte
{
namespace stm
{
namespace nm
{

/// @brief: Mock implementation of nm::CNetworkManagerProject
CNetworkManagerProject::CNetworkManagerProject(eh::CIEventHandler&            f_eh,
                                               ecucfg::CConfigManagerProject& f_ecucfg,
                                               const std::string&             f_subsystemName)
    : CNetworkManager(f_eh, f_subsystemName)
    , m_ecucfg(f_ecucfg)
{
}

void CNetworkManagerProject::handleEvent(uint64_t /*f_event*/, const std::string& /*f_data*/) {}

CNetworkManagerProject::~CNetworkManagerProject() = default;

}  // namespace nm
}  // namespace stm
}  // namespace vrte
}  // namespace bosch

#endif  // MOCK_NETWORKMANAGERPROJECT_H_INCLUDED
