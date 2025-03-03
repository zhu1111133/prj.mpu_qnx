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
/// @file      src/bosch/vrte/stm/cm/componentgroup.cpp
/// @brief     A group of components expected to do things together (implementation).
/// @copyright Robert Bosch GmbH 2018-2021
/// @author    VRTE StM Team
//
//=============================================================================

#define STM_LOG_CONTEXT CM
#include "bosch/vrte/stm/logging.hpp"

#include "bosch/vrte/stm/cm/componentgroup.hpp"
#include "bosch/vrte/stm/stringutils.hpp"

#include <algorithm>

namespace bosch
{
namespace vrte
{
namespace stm
{
namespace cm
{

CComponentGroup::CComponentGroup(const std::string&              f_name,
                                 const std::vector<std::string>& f_components,
                                 uint64_t                        f_allComponentsRegisteredEvent,
                                 uint64_t                        f_allComponentsReachedFirstStateEvent)
    : m_name(f_name)
    , m_notRegistered(f_components)
    , m_notReachedFirstState(f_components)
    , m_registeredEvent(f_allComponentsRegisteredEvent)
    , m_reachedFirstStateEvent(f_allComponentsReachedFirstStateEvent)
{
}

bool CComponentGroup::onComponentRegistered(const std::string& f_name)
{
    bool ret{false};

    if (RemoveFromList(f_name, m_notRegistered))
    {
        ret = m_notRegistered.empty();
    }

    return ret;
}

bool CComponentGroup::onComponentChangedState(const std::string& f_name)
{
    bool ret{false};

    if (RemoveFromList(f_name, m_notReachedFirstState))
    {
        ret = m_notReachedFirstState.empty();
    }

    return ret;
}

}  // namespace cm
}  // namespace stm
}  // namespace vrte
}  // namespace bosch
