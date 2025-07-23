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
/// @file      extras/plugins/external_interfaces/ecureset_request/ecuresetrequestpersistency.cpp
/// @brief     Implementation of persistency class for ecuresetrequest
/// @copyright DENSO Corporation 2018-2022
/// @author    VRTE StM Team
//
//=============================================================================

#define STM_LOG_CONTEXT EH
#include "bosch/vrte/stm/logging.hpp"

#include "ecuresetrequestpersistency.hpp"

#include "bosch/vrte/stm/event.hpp"
#include "bosch/vrte/stm/persistency/ipersistencyhandler.hpp"
#include "bosch/vrte/stm/processconfig.hpp"
#include "bosch/vrte/stm/stringutils.hpp"
namespace bosch
{
namespace vrte
{
namespace stm
{
namespace eh
{

CEcuResetPersistency::CEcuResetPersistency(persistency::CIPersistencyHandler& f_persistency)
    : m_persistency(f_persistency)
{
}

bool CEcuResetPersistency::isRapidShutdownEnabled()
{
    auto ret{true};

    std::string val;
    if (!m_persistency.readFromFile(PER_KEY_RAPID_SHUTDOWN_REQUEST_SESSION, val))
    {
        LOG_ERROR() << "Error reading " << quote(PER_KEY_RAPID_SHUTDOWN_REQUEST_SESSION);
    }
    else
    {
        if (val.size() > 0)
        {
            ret = val == PER_VALUE_RAPID_SHUTDOWN_ENABLED;
        }
    }

    return ret;
}

void CEcuResetPersistency::changeRapidShutdownFlag(bool f_enabled)
{
    if (!m_persistency.writeToFile(PER_KEY_RAPID_SHUTDOWN_REQUEST_SESSION,
                                   f_enabled ? PER_VALUE_RAPID_SHUTDOWN_ENABLED : PER_VALUE_RAPID_SHUTDOWN_DISABLED))
    {
        LOG_ERROR() << "Error writing " << quote(PER_KEY_RAPID_SHUTDOWN_REQUEST_SESSION);
    }

    m_persistency.flush();
}

}  // namespace eh
}  // namespace stm
}  // namespace vrte
}  // namespace bosch
