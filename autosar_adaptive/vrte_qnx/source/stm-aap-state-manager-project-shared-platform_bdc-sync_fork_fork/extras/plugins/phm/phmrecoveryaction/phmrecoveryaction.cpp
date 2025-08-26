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
/// @file      extras/plugins/phm/phmrecoveryaction/phmrecoveryaction.cpp
/// @brief     implementation of phmrecoveryaction
/// @copyright Robert Bosch GmbH 2018-2024
/// @author    VRTE StM Team
//
//=============================================================================

#define STM_LOG_CONTEXT EH
#include "phmrecoveryaction.hpp"
#include "bosch/vrte/stm/logging.hpp"
#include "bosch/vrte/stm/stringutils.hpp"

namespace bosch
{
namespace vrte
{
namespace stm
{
namespace eh
{

CPhmRecoveryAction::CPhmRecoveryAction(const ara::core::InstanceSpecifier& instance,
                                       CIEventHandler&                     f_eh,
                                       ecucfg::CIConfigManager&            f_ecucfg)
    : CIExternalInterface()
    , ara::phm::RecoveryAction(instance)
    , m_eh(f_eh)
    , m_InterfacePluginName("PLUGIN_PHM_RECOVERY_ACTION")
    , m_events([&](uint64_t f_event, const String& f_data) { handleEvent(f_event, f_data); },
               CLogger::Context::EH,
               "IF_PhmRecoveryAction")
    , m_wait_list_lock()
    , m_wait_list()
    , m_completed_list()
    , m_ecucfg(f_ecucfg)
{
    static_cast<void>(f_ecucfg);
    static_cast<void>(m_eh.intRegisterAtEventHandler(*this, m_InterfacePluginName, true));

    // Start processing of events
    m_events.start();

    auto res{Offer()};
    if (!res)
    {
        ara::core::ErrorCode error{res.Error()};
        LOG_ERROR() << "Offer failed: " << error.Message() << " [" << error.SupportData() << "]";
    }
}

CPhmRecoveryAction::~CPhmRecoveryAction()
{
    StopOffer();

    static_cast<void>(m_eh.intRemoveClientAtEventHandler(*this, m_InterfacePluginName, true));
}

std::shared_ptr<CPhmRecoveryAction::WaitElement> CPhmRecoveryAction::addToWaitList(const String& f_eventString)
{
    std::lock_guard<std::mutex> guard{m_wait_list_lock};
    auto                        it{m_wait_list.find(f_eventString)};
    if (it == m_wait_list.end())
    {
        // create element
        std::shared_ptr<WaitElement> elmentPtr{stm_make_shared<WaitElement>(std::allocator_arg, allocator)};
        m_wait_list[f_eventString] = elmentPtr;
        return elmentPtr;
    }
    else
    {
        return std::shared_ptr<WaitElement>(nullptr);
    }
}

void CPhmRecoveryAction::removeFromWaitList(const String& f_eventString)
{
    std::lock_guard<std::mutex> guard{m_wait_list_lock};
    static_cast<void>(m_wait_list.erase(f_eventString));
}

std::shared_ptr<CPhmRecoveryAction::WaitElement> CPhmRecoveryAction::findInWaitList(const String& f_eventString)
{
    std::lock_guard<std::mutex> guard{m_wait_list_lock};
    auto                        it{m_wait_list.find(f_eventString)};
    if (it == m_wait_list.end())
    {
        return std::shared_ptr<WaitElement>(nullptr);
    }
    else
    {
        return it->second;
    }
}

void CPhmRecoveryAction::RecoveryHandler(const ara::exec::ExecutionErrorEvent& executionError,
                                         ara::phm::TypeOfSupervision           supervision)
{
    static_cast<void>(executionError);
    static_cast<void>(supervision);
    // intentionally left blank
    // this function is obsolete
    LOG_WARN() << "This function is obsolete!";
}

ara::phm::PmrFuture<bool> CPhmRecoveryAction::RecoveryHandlerAsync(const ara::exec::ExecutionErrorEvent& executionError,
                                                                   ara::phm::TypeOfSupervision           supervision)
{
    static_cast<void>(supervision);
    const String fgName{
        SplitStringAndGetLast(String(executionError.functionGroup.GetFunctionGroupNamePath().data()), '/')};
    LOG_INFO() << "CPhmRecoveryAction::RecoveryHandler: function group \"" << fgName << "\" error event \""
               << executionError.executionError << "\"";

    {
        // workaround for PHM lib crash that happens as soon as promise is destroyed
        // promise destruction is delayed until next event from PHM lib (PWI #61844)
        std::lock_guard<std::mutex> guard{m_wait_list_lock};
        m_completed_list.clear();
    }

    const auto eventString{
        CreateFGRequestData(Vector<String>{fgName}, String(std::to_string(executionError.executionError)))};
    auto promisePtr{addToWaitList(eventString)};
    if (promisePtr != nullptr)
    {
        m_eh.acceptEvent(EV_EH_SET_SM_EXEC_ERROR_EVENT, eventString);

        return promisePtr->get_future();
    }
    else
    {
        LOG_ERROR() << "CPhmRecoveryAction::RecoveryHandler: still waiting in another thread for \"" << eventString
                    << "\"";

        // In this case, the same error is reported consecutively for the same FG.
        // Such error reports are evaluated as a failure in FGM, hence negative response is returned
        ara::phm::PmrPromise<bool> promise{std::allocator_arg, allocator};
        promise.set_value(false);
        return promise.get_future();
    }
}

void CPhmRecoveryAction::acceptEventFromEh(const uint64_t f_event, const String& f_data)
{
    m_events.push(f_event, f_data);
}

void CPhmRecoveryAction::handleEvent(uint64_t f_event, const String& f_data)
{
    switch (f_event)
    {
    case EV_SH_ALIVE_TOKEN:
    {
        m_eh.acceptEvent(EV_SH_ALIVE_TOKEN_RESPONSE, m_InterfacePluginName);
        break;
    }
    case EV_EH_SET_SM_EXEC_ERROR_EVENT_SUCCESS:
    case EV_EH_SET_SM_EXEC_ERROR_EVENT_FAILED:
    {
        // #51870: function return shared_ptr
        // coverity[autosar_cpp14_a18_5_8_violation:FALSE]
        auto promisePtr{findInWaitList(f_data)};
        if (promisePtr != nullptr)
        {
            LOG_INFO() << "CPhmRecoveryAction::RecoveryHandler : send result back \""
                       << m_eh.getEventInfo(f_event, f_data) << "\"";

            promisePtr->set_value(EV_EH_SET_SM_EXEC_ERROR_EVENT_SUCCESS == f_event);

            removeFromWaitList(f_data);

            // workaround for PHM lib crash (PWI #61844)
            // store promise until next PHM event
            std::lock_guard<std::mutex> guard{m_wait_list_lock};
            m_completed_list.push_back(std::move(promisePtr));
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
