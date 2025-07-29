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
/// @file      tests/VRTE_UT/mocks/extras/plugins/external_interfaces/update_request/mock_updatepersistency.hpp
/// @brief     Mock of CUpdatePersistency
/// @copyright Robert Bosch GmbH 2018-2024
/// @author    VRTE StM Team
//
//=============================================================================

#ifndef MOCK_UPDATEPERSISTENCY_HPP_INCLUDED
#define MOCK_UPDATEPERSISTENCY_HPP_INCLUDED

#include "bosch/vrte/stm/mock_base.hpp"
#include "extras/plugins/external_interfaces/update_request/updatepersistency.hpp"

namespace bosch
{
namespace vrte
{
namespace stm
{
namespace eh
{

class Mock_CUpdatePersistency
{
public:
    MOCK_CONST_METHOD0(isUpdateSessionActive, bool());
    MOCK_METHOD1(clear, bool(bool));
    MOCK_METHOD0(isInitPerSuccess, bool());
};

Mock_CUpdatePersistency* g_Mock_CUpdatePersistencyPtr = nullptr;

CREATE_MOCK_INSTANCE(Mock_CUpdatePersistency, g_Mock_CUpdatePersistencyPtr);

CUpdatePersistency::CUpdatePersistency(persistency::CIPersistencyHandler& f_persistency)
    : m_persistency(f_persistency)
{
}

bool CUpdatePersistency::isUpdateSessionActive() const
{
    return g_Mock_CUpdatePersistencyPtr->isUpdateSessionActive();
}
bool CUpdatePersistency::clear(bool f_updateActive)
{
    return g_Mock_CUpdatePersistencyPtr->clear(f_updateActive);
}
bool CUpdatePersistency::isInitPerSuccess()
{
    return g_Mock_CUpdatePersistencyPtr->isInitPerSuccess();
}

}  // namespace eh
}  // namespace stm
}  // namespace vrte
}  // namespace bosch

#endif  // MOCK_UPDATEPERSISTENCY_HPP_INCLUDED
