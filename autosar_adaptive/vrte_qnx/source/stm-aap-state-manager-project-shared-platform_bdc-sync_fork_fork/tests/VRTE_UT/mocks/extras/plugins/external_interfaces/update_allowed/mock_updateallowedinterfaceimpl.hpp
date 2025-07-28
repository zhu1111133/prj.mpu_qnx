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
/// @file      tests/VRTE_UT/mocks/extras/plugins/external_interfaces/update_allowed/mock_updateallowedinterfaceimpl.hpp
/// @brief     Mock of CUpdateAllowedSkeletonImpl
/// @copyright Robert Bosch GmbH 2023
/// @author    VRTE StM Team
//
//=============================================================================

#ifndef MOCK_UPDATEALLOWEDINTERFACEIMPL_HPP_INCLUDED
#define MOCK_UPDATEALLOWEDINTERFACEIMPL_HPP_INCLUDED

#include "bosch/vrte/stm/mock_base.hpp"
#include "extras/plugins/external_interfaces/update_allowed/updateallowedinterfaceimpl.hpp"

namespace bosch
{
namespace vrte
{
namespace stm
{
namespace eh
{

class Mock_CUpdateAllowedSkeletonImpl
{
public:
    MOCK_METHOD2(acceptEventFromEh, void(const uint64_t, const String&));
};

Mock_CUpdateAllowedSkeletonImpl* g_Mock_CUpdateAllowedSkeletonImplPtr = nullptr;

CREATE_MOCK_INSTANCE(Mock_CUpdateAllowedSkeletonImpl, g_Mock_CUpdateAllowedSkeletonImplPtr);

CUpdateAllowedSkeletonImpl::CUpdateAllowedSkeletonImpl(CIEventHandler& f_eh)
    : m_eh(f_eh)
{
}

CUpdateAllowedSkeletonImpl::~CUpdateAllowedSkeletonImpl() {}

void CUpdateAllowedSkeletonImpl::acceptEventFromEh(const uint64_t f_event, const String& f_data)
{
    g_Mock_CUpdateAllowedSkeletonImplPtr->acceptEventFromEh(f_event, f_data);
}

}  // namespace eh
}  // namespace stm
}  // namespace vrte
}  // namespace bosch

#endif  // MOCK_UPDATEALLOWEDINTERFACEIMPL_HPP_INCLUDED
