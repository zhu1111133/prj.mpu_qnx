//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2023 by Robert Bosch GmbH
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      extras/plugins/phm/phmrecoveryaction/phmrecoveryaction.cpp
/// @brief     implementation of phmrecoveryaction
/// @copyright Robert Bosch GmbH 2023
/// @author    VRTE StM Team
//
//=============================================================================

#define STM_LOG_CONTEXT EH
#include "bosch/vrte/stm/logging.hpp"

#include "phmrecoveryaction.hpp"

namespace bosch
{
namespace vrte
{
namespace stm
{
namespace eh
{

/// Unique name of the interface plugin
static constexpr const char* g_InterfacePluginName = "PLUGIN_PHM_RECOVERY_ACTION";

CPhmRecoveryAction::CPhmRecoveryAction(const ara::core::InstanceSpecifier& instance,
                                       CIEventHandler&                     f_eh,
                                       ecucfg::CIConfigManager&            f_ecucfg)
    : CIExternalInterface()
    , ara::phm::RecoveryAction(instance)
    , m_eh(f_eh)
    , m_events([&](uint64_t f_event, const std::string& f_data) { handleEvent(f_event, f_data); },
               CLogger::Context::EH,
               std::string("IF_PhmRecoveryAction"))
    , m_wait_list_lock()
    , m_wait_list()
    , m_ecucfg(f_ecucfg)
{
    static_cast<void>(f_ecucfg);
    static_cast<void>(m_eh.intRegisterAtEventHandler(*this, std::string(g_InterfacePluginName), true));

    // Start processing of events
    m_events.start();

    auto res = Offer();
    if (!res)
    {
        ara::core::ErrorCode error = res.Error();
        LOG_ERROR() << "Offer failed: " << error.Message() << " [" << error.SupportData() << "]";
    }
}

CPhmRecoveryAction::~CPhmRecoveryAction()
{
    StopOffer();

    static_cast<void>(m_eh.intRemoveClientAtEventHandler(*this, std::string(g_InterfacePluginName), true));
}

std::shared_ptr<std::timed_mutex> CPhmRecoveryAction::addToWaitList(const std::string& f_eventString)
{
    std::lock_guard<std::mutex> guard(m_wait_list_lock);
    auto                        it = m_wait_list.find(f_eventString);
    if (it == m_wait_list.end())
    {
        // create element
        auto mutexPtr = std::make_shared<std::timed_mutex>();
        mutexPtr->lock();
        m_wait_list[f_eventString] = mutexPtr;
        return mutexPtr;
    }
    else
    {
        return std::shared_ptr<std::timed_mutex>(nullptr);
    }
}

void CPhmRecoveryAction::removeFromWaitList(const std::string& f_eventString)
{
    std::lock_guard<std::mutex> guard(m_wait_list_lock);
    static_cast<void>(m_wait_list.erase(f_eventString));
}

std::shared_ptr<std::timed_mutex> CPhmRecoveryAction::findInWaitList(const std::string& f_eventString)
{
    std::lock_guard<std::mutex> guard(m_wait_list_lock);
    auto                        it = m_wait_list.find(f_eventString);
    if (it == m_wait_list.end())
    {
        return std::shared_ptr<std::timed_mutex>(nullptr);
    }
    else
    {
        return it->second;
    }
}

void CPhmRecoveryAction::RecoveryHandler(const ara::exec::ExecutionErrorEvent& f_executionError,
                                         ara::phm::TypeOfSupervision           f_supervision)
{
    static_cast<void>(f_supervision);
    const auto fgName = std::string(f_executionError.functionGroup.short_name.data());
    LOG_INFO() << "CPhmRecoveryAction::RecoveryHandler: function group \"" << fgName << "\" error event \""
               << f_executionError.executionError << "\"";

    std::string functionGroupState;
    if (!m_ecucfg.getFGRecoveryAction(functionGroupState, static_cast<uint32_t>(f_executionError.executionError),
                                      fgName))
    {
        // set the default function-group-state to "Off"
        functionGroupState = "Off";
    }
    const auto eventString = CreateFGRequestData(std::vector<std::string>{fgName}, functionGroupState);
    auto       mutexToWait = addToWaitList(eventString);
    if (mutexToWait != nullptr)
    {
        m_eh.acceptEvent(EV_FGM_EXECUTION_ERROR, CreateFGRequestData(std::vector<std::string>{fgName},
                                                                     std::to_string(f_executionError.executionError)));
        if (mutexToWait->try_lock_for(std::chrono::seconds(3)))
        {
            LOG_INFO() << "CPhmRecoveryAction::RecoveryHandler: got result for event \"" << eventString << "\"";
        }
        else
        {
            LOG_INFO() << "CPhmRecoveryAction::RecoveryHandler: timeout for event \"" << eventString << "\"";
        }
        removeFromWaitList(eventString);
    }
    else
    {
        LOG_ERROR() << "CPhmRecoveryAction::RecoveryHandler: still waiting in another thread for \"" << eventString
                    << "\"";
    }
}

void CPhmRecoveryAction::acceptEventFromEh(const uint64_t f_event, const std::string& f_data)
{
    m_events.push(f_event, f_data);
}

void CPhmRecoveryAction::handleEvent(uint64_t f_event, const std::string& f_data)
{
    switch (f_event)
    {
    case EV_SH_ALIVE_TOKEN:
    {
        m_eh.acceptEvent(EV_SH_ALIVE_TOKEN_RESPONSE, std::string(g_InterfacePluginName));
        break;
    }
    case EV_FGM_SET_FG_STATE_SUCCESS:
    {
        auto waitElementMutex = findInWaitList(f_data);
        if (waitElementMutex != nullptr)
        {
            LOG_INFO() << "CPhmRecoveryAction::RecoveryHandler : send result back \""
                       << m_eh.getEventInfo(f_event, f_data) << "\"";
            waitElementMutex->unlock();
        }
        break;
    }
    default:
    {
        break;
    }
    }
}

}  // namespace eh
}  // namespace stm
}  // namespace vrte
}  // namespace bosch
