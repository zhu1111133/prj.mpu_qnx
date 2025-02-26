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
/// @file      libs/eh/src/bosch/vrte/stm/eh/eventnames.cpp
/// @brief     Event names container which allows to add and get event names
/// @copyright Robert Bosch GmbH 2018-2024
/// @author    VRTE StM Team
//
//=============================================================================

#define STM_LOG_CONTEXT EH

#include "bosch/vrte/stm/eh/eventnames.hpp"
#include "bosch/vrte/stm/event.hpp"
#include "bosch/vrte/stm/logging.hpp"

namespace bosch
{
namespace vrte
{
namespace stm
{
namespace eh
{

CEventNames::CEventNames(std::map<uint64_t, const std::string>& f_eventNameMap)
    : CIEventNames()
{
    for (auto& it : f_eventNameMap)
    {
        m_eventNameMap.insert(std::pair<uint64_t, const bosch::vrte::stm::String>(it.first, it.second.c_str()));
    }
}

bool CEventNames::add(uint64_t f_event, const String& f_name)
{
    // @todo Use a mutex to protect the access to m_eventNameMap
    auto insertionResult{m_eventNameMap.insert(std::pair<uint64_t, const String>(f_event, f_name))};

    if (false == insertionResult.second)
    {
        LOG_WARN() << "Event " << f_event << "already exists with name " << quote(m_eventNameMap[f_event])
                   << " and can't add " << quote(f_name);
    }

    return insertionResult.second;
}

bool CEventNames::get(uint64_t f_event, String& f_name)
{
    // @todo Use a mutex to protect the access to m_eventNameMap

    bool result{};

    auto it{m_eventNameMap.find(f_event)};

    if (it == m_eventNameMap.end())
    {
        // @todo Uncomment the below LOG_WARN() as soon as all events are
        //       defined by *.event files. From then on trying the get the
        //       name of an event which is not defined in a *.events file
        //       is an error (warning).
        //
        // LOG_WARN() << "Event " << strevent(f_event) << " doesn't exist";

        f_name = strevent(f_event);
        result = false;
    }
    else
    {
        f_name = it->second;
        result = true;
    }

    return result;
}

}  // namespace eh
}  // namespace stm
}  // namespace vrte
}  // namespace bosch
