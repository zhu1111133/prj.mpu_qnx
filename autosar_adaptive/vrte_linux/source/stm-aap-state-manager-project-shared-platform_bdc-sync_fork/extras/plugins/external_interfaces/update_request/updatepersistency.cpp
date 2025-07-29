//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018-2022 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      extras/plugins/external_interfaces/update_request/updatepersistency.cpp
/// @brief     Handling persisted SOTA values (implementation).
/// @copyright Robert Bosch GmbH 2018-2022
/// @author    STM Team
//
//=============================================================================

#define STM_LOG_CONTEXT EH
#include "bosch/vrte/stm/logging.hpp"

#include "updatepersistency.hpp"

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

CUpdatePersistency::CUpdatePersistency(persistency::CIPersistencyHandler& f_persistency)
    : m_persistency(f_persistency)
{
}

bool CUpdatePersistency::isUpdateSessionActive()
{
    auto ret{false};

    std::string val;
    if (!m_persistency.readFromFile(PER_KEY_UPDATE_SESSION, val))
    {
        LOG_ERROR() << "Error reading " << quote(PER_KEY_UPDATE_SESSION);
    }
    else
    {
        ret = val == PER_VALUE_UPDATE_SESSION_ACTIVE;
    }

    return ret;
}

void CUpdatePersistency::clear(bool f_updateActive)
{
    if (!m_persistency.writeToFile(PER_KEY_UPDATE_SESSION, f_updateActive ? PER_VALUE_UPDATE_SESSION_ACTIVE
                                                                          : PER_VALUE_UPDATE_SESSION_INACTIVE))
    {
        LOG_ERROR() << "Error writing " << quote(PER_KEY_UPDATE_SESSION);
    }

    if (!m_persistency.writeToFile(PER_KEY_VERIFY_UPDATE, std::string("null")))
    {
        LOG_ERROR() << "Error writing " << quote(PER_KEY_VERIFY_UPDATE);
    }

    m_persistency.flush();
}

void CUpdatePersistency::addVerifyUpdateFGs(const std::vector<std::string>& f_fgs)
{
    std::string val;
    if (!m_persistency.readFromFile(PER_KEY_VERIFY_UPDATE, val))
    {
        LOG_ERROR() << "Error reading " << quote(PER_KEY_VERIFY_UPDATE);
    }
    else
    {
        if (val == "null" || val.empty())
        {
            val.clear();
        }
        else
        {
            val += FUNCTION_GROUP_LIST_DELIMITER;
        }

        val += JoinStrings(f_fgs, FUNCTION_GROUP_LIST_DELIMITER);

        if (!m_persistency.writeToFile(PER_KEY_VERIFY_UPDATE, val))
        {
            LOG_ERROR() << "Error writing " << quote(PER_KEY_VERIFY_UPDATE);
        }
        else
        {
            LOG_INFO() << "Wrote " << quote(val) << " to " << quote(PER_KEY_VERIFY_UPDATE);
        }
    }

    m_persistency.flush();
}

std::vector<std::string> CUpdatePersistency::getVerifyUpdateFGs() const
{
    std::vector<std::string> ret;

    std::string val;
    if (!m_persistency.readFromFile(PER_KEY_VERIFY_UPDATE, val))
    {
        LOG_ERROR() << "Error reading " << quote(PER_KEY_VERIFY_UPDATE);
    }
    else
    {
        if (val != "null" && !val.empty())
        {
            ret = SplitString(val, FUNCTION_GROUP_LIST_DELIMITER);
        }
    }

    return ret;
}

bool CUpdatePersistency::isInitPerSuccess()
{
    return m_persistency.isInitializedSuccess();
}

}  // namespace eh
}  // namespace stm
}  // namespace vrte
}  // namespace bosch
