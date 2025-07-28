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
/// @file      extras/plugins/eh/seh_ecuresetrequest/sehecurstreqimpl.cpp
/// @brief     SEH Ecu Reset Request implementation
/// @copyright Robert Bosch GmbH 2018-2022
/// @author    VRTE StM Team
//
//=============================================================================

#define STM_LOG_CONTEXT EH
#include "bosch/vrte/stm/logging.hpp"

#include "sehecurstreqimpl.hpp"
// Event Handler connection
#include "bosch/vrte/stm/eh/ieventhandler.hpp"
// Event definition for this interface
#include "bosch/vrte/stm/event.hpp"
#include "bosch/vrte/stm/stringutils.hpp"

#include <algorithm>

namespace bosch
{
namespace vrte
{
namespace stm
{
namespace eh
{
CSehEcuRstReqImpl::CSehEcuRstReqImpl(CIEventHandler& f_eh, const ecucfg::CIConfigManager& f_ecucfg)
    : m_eh(f_eh)
    , m_events(std::bind(&CSehEcuRstReqImpl::handleEvent, this, std::placeholders::_1, std::placeholders::_2),
               CLogger::Context::EH,
               "SEH_EcuResetRequest")
    , m_ecucfg(f_ecucfg)
{
    static_cast<void>(LOG_DEBUG());
    // Start event processing thread
    m_events.start();

    // Register at Event Handler in order to get events from STM context
    auto retCode = m_eh.intRegisterAtEventHandler(*this, std::string("PLUGIN_SEH_ECU_RST_REQ"), false);
    if (EStdReturnType::OK == retCode)
    {
        LOG_DEBUG() << " Special Event Handler EcuResetRequest plugin registered at EH";
    }
    else
    {
        LOG_ERROR() << " Special Event Handler EcuResetRequest plugin failed to register at EH";
    }
}

CSehEcuRstReqImpl::~CSehEcuRstReqImpl()
{
    static_cast<void>(LOG_DEBUG());

    // deregister at EH
    static_cast<void>(
        m_eh.intRemoveClientAtEventHandler(*this, std::string("PLUGIN_SEH_ECU_RST_REQ"),
                                           false));  // since we're already dead, can't do much if deregistration fails
}

void CSehEcuRstReqImpl::acceptEventFromEh(const uint64_t f_event, const std::string& f_data)
{
    m_events.push(f_event, f_data);
}

void CSehEcuRstReqImpl::updateFgList()
{
    const auto& fgInfoList = m_ecucfg.getFGDataInfoList();

    for (const auto& fgInfo : fgInfoList)
    {
        if (fgInfo.m_fgName != "MachineFG")
        {
            m_fgNames.push_back(fgInfo.m_fgName);
        }
    }
}

void CSehEcuRstReqImpl::handleEcurrRequest(const std::string& f_data)
{
    bool        resetRequestStatus = true;
    std::string retData;
    m_osmState = "";
    if (f_data == "0")
    {
        LOG_INFO() << "ECU Reset Request type : SoftReset";
        // All FGs will be set to Off ( MachineFG doesn't have this state)
        m_resettype = "Off";
        // Read the ecuCFG and get the list of existng FGs, put them into a string and pass it to the variable
        // below. e.g. "DefaultFG,PlatformFG;" MachineFG MUST NOT BE in that list!
        updateFgList();
        m_fgUseToReset = JoinStrings(m_fgNames, ',');

        LOG_DEBUG() << "FG list :  " << m_fgUseToReset;
    }
    else if (f_data == "1")
    {
        LOG_INFO() << "ECU Reset Request type : HardReset";
        m_resettype    = "Restart";
        m_fgUseToReset = "MachineFG";
    }
    else if (f_data == "2")
    {
        LOG_INFO() << "ECU Reset Request type : KeyOffOnReset";
        m_resettype    = "Restart";
        m_fgUseToReset = "MachineFG";
    }
    else if (f_data == "3")
    {
        LOG_INFO() << "ECU Reset Request type : CustomReset";
        resetRequestStatus = false;
        retData            = "CustomResetTypeNotSupported";
    }
    else
    {
        LOG_WARN() << "Invalid ECU Reset Request type";
        resetRequestStatus = false;
        retData            = "ResetTypeNotSupported";
    }

    if (resetRequestStatus)
    {
        // Request permission at OSM
        m_eh.acceptEvent(EV_EH_OSM_REQUEST_STATE_DIAGNOSTICRESET);
    }
    else
    {
        m_eh.acceptEvent(EV_EH_ECURR_REJECTED, retData);
    }
}

void CSehEcuRstReqImpl::handleEvent(const uint64_t f_event, const std::string& f_data)
{
    switch (f_event)
    {
    case EV_EH_ECURR_REQUEST:
    {
        handleEcurrRequest(f_data);
    }
    break;
    case EV_OSM_REQUEST_RESET_OK:
    {
        m_eh.acceptEvent(EV_EH_ECURR_ACCEPTED);
        m_osmState = "OSM_STATE_DIAGNOSTICRESET";
    }
    break;
    case EV_OSM_REQUEST_RESET_NOK:
    {
        m_eh.acceptEvent(EV_EH_ECURR_REJECTED);
    }
    break;
    case EV_EH_ECURR_EXEC_RESET:
    {
        if (m_osmState == "OSM_STATE_DIAGNOSTICRESET")
        {
            LOG_DEBUG() << "Requesting reset execution of Reset type : " << m_resettype;

            m_exeResetState = true;

            m_eh.acceptEvent(EV_EH_SET_FG_STATE, m_fgUseToReset + FUNCTION_GROUP_STATE_ADD_DELIMITER + m_resettype);
        }
        else
        {
            LOG_WARN() << "Execute reset is not possible, ResetRequest call wasn't successfull";
        }
    }
    break;
    case EV_FGM_SET_FG_STATE_SUCCESS:
    {
        if (!m_exeResetState)
        {
            break;
        }

        std::vector<std::string> fgNames;
        std::string              state;
        if (!ParseFGRequestData(f_data, fgNames, state))
        {
            LOG_ERROR() << "Could not parse " << quote(f_data);
            break;
        }

        if (state != "Off")
        {
            break;
        }

        for (const auto& fgName : fgNames)
        {
            if (std::find(m_fgNames.begin(), m_fgNames.end(), fgName) == m_fgNames.end())
            {
                continue;
            }

            if (checkFgsToReset(fgName))
            {
                m_eh.acceptEvent(EV_EH_ECURR_EXEC_RESET_DONE);
                m_exeResetState = false;
            }
        }
    }
    break;
    case EV_FGM_SET_FG_STATE_FAIL:
    {
        if (m_exeResetState)
        {
            LOG_ERROR() << "FG SET state for RESET REUQEST failed " << quote(f_data);
        }
    }
    break;
    default:
        break;
    }
}

bool CSehEcuRstReqImpl::checkFgsToReset(const std::string& f_name)
{
    bool ret{false};

    if (RemoveFromList(f_name, m_fgNames))
    {
        ret = m_fgNames.empty();
    }

    return ret;
}

}  // namespace eh
}  // namespace stm
}  // namespace vrte
}  // namespace bosch
