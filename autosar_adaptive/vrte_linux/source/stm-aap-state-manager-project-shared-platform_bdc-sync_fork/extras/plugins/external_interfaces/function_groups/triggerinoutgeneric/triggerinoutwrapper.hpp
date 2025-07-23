//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018-2023 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      extras/plugins/external_interfaces/function_groups/triggerinoutgeneric/triggerinoutwrapper.hpp
/// @brief     A generic implementation of TriggerInOut Service interface
/// @copyright Robert Bosch GmbH 2018-2023
/// @author    VRTE StM Team
//
//=============================================================================
//
// This file provides a generic implementatiom of TriggerInOut Service
// interface. Provision is given to configure the valid states and valid events

#ifndef TRIGGERINOUTWRAPPER_HPP_INCLUDED
#define TRIGGERINOUTWRAPPER_HPP_INCLUDED

#include "bosch/vrte/stm/ecucfg/iconfigmanager.hpp"
#include "bosch/vrte/stm/ecucfg/specificprojectconfig.hpp"
#include "bosch/vrte/stm/eh/ieventhandler.hpp"
#include "bosch/vrte/stm/eh/iexternalinterface.hpp"
#include "bosch/vrte/stm/eventloop.hpp"
#include "bosch/vrte/stm/fgm/functiongroupconfigureproject.hpp"
#include "bosch/vrte/stm/logging.hpp"
#include "bosch/vrte/stm/stringutils.hpp"
#include "bosch/vrte/stm/timeoutthread.hpp"

#include <atomic>
#include <chrono>
#include <cstdint>
#include <memory>
#include <vector>

namespace bosch
{
namespace vrte
{
namespace stm
{
namespace eh
{

using eventToErrorCode_t = std::map<uint64_t, ara::sm::FunctionGroupStateErrorSet>;

// Mapping of Function Group Set Event names to enumeration values of error code.
static const eventToErrorCode_t g_mapFGMSetEventToErrorCode{
    {EV_FGM_SET_FG_STATE_SUCCESS, ara::sm::FunctionGroupStateErrorSet::kSuccess},
    {EV_FGM_SET_FG_STATE_FAIL, ara::sm::FunctionGroupStateErrorSet::kFailed},
    {EV_FGM_SET_FG_STATE_INVALID, ara::sm::FunctionGroupStateErrorSet::kInvalid}};

// List of returnted event of FGM when requesting to set state of FG.
static const std::vector<uint64_t> g_listFGMReturnedEvents{EV_FGM_SET_FG_STATE_SUCCESS, EV_FGM_SET_FG_STATE_FAIL,
                                                           EV_FGM_SET_FG_STATE_INVALID};

/// @brief      Template class for handling a TriggerInOut Interafce for a Function Group.
/// @details    This class can be instantiated by providing a ara::com skeleton class of a TriggerInOut Service
///             interface as the template parameter. One TriggerInOut_<FunctionGroup> ara::com interface is added per
///             configured function group. Trigger field of this service interface accepts one state change request from
///             an ara::com client. The request contains one of the configured FunctionGroupState (as a string). The
///             request is forwarded to the FGM which in turn forwards it to ExM and receives a state change
///             notification result. STM on receiving the notification, notifies all the clients of this service
///             interface about the result of state change. The notification contains an ErrorCode and CurrentState. The
///             ErrorCodes are fixed by the Autosar spec. Hence, they will not change. Only things that are configurable
///             are the names of the FunctionGroups and the FunctionGroupStates. Currently the FunctionGroup States are
///             enumerated and internal events are generated based on those enumerations. We have to somehow get rid of
///             this enumeration logic and work directly with the string events. This would help in an easy
///             configuration of the service interface implementation class.
///             Additionally, the class must be configured with the following
///                1. FGM events it would handle
///                2. Valid states that a client can trigger
///                3. Mapping of valid states to internal events to be triggered on a state change request
///             An example usage of this class is provided in the UT.
template <class _TSkeleton, typename _TGet, typename _TSet> class CTriggerInOutWrapper : public CIExternalInterface
{
public:
    /// @brief       Constructor
    /// @param[in]   f_eh: reference to EH
    /// @param[in]   f_ecucfg        : Reference to ConfigManager
    /// @param[in]   f_interfaceName : Service Interface name
    /// @param[in]   f_SkelInstance  : Pointer to the instance of the interface
    /// @param[in]   f_pluginName    : Unique name of the external interface plugin which holds this wrapper object
    CTriggerInOutWrapper(CIEventHandler&                f_eh,
                         const ecucfg::CIConfigManager& f_ecucfg,
                         const std::string&             f_interfaceName,
                         std::unique_ptr<_TSkeleton>&&  f_SkelInstance,
                         const std::string&             f_pluginName)
        : m_triggerInOut(std::move(f_SkelInstance))
        , m_eh(f_eh)
        , m_ecucfg(f_ecucfg)
        , m_events(
              std::bind(&CTriggerInOutWrapper::handleEvent, this, std::placeholders::_1, std::placeholders::_2),
              CLogger::Context::EH,
              "IF_" + f_interfaceName,
              f_ecucfg.getDuration(ecucfg::EVENTLOOP_TIMEOUT_PARAMETER_NAME, ecucfg::EVENTLOOP_TIMEOUT_DEFAULT_VALUE))
        , m_eventToErrorCode(g_mapFGMSetEventToErrorCode)
        , m_interfaceName(f_interfaceName)
        // According to TPS_Manifest [TPS_MANI_03195], every Function Group must have an "Off" Mode Declaration which
        // will be the initial state of a Function Group
        , m_currState("Off")
        , m_supportedEvents(g_listFGMReturnedEvents)
        , m_pluginName(f_pluginName)
        , m_timeoutThread(std::string("TriggerInOut_Timer_Ref"), "TriggerInOut_Timer_" + f_interfaceName)
    {
        static_cast<void>(LOG_DEBUG());

        // Until C++20, the initial state of an std::atomic_flag is undefined.
        m_requestActive.clear();

        // Register the module with event handler
        auto retCode = m_eh.intRegisterAtEventHandler(*this, m_pluginName, true);
        if (EStdReturnType::OK == retCode)
        {
            LOG_DEBUG() << m_interfaceName << " Interface Registered at EH";
        }
        else
        {
            LOG_DEBUG() << m_interfaceName << " Failed to register interface at EH";
        }

        // load the value fgmResponseTimeoutDuration from arxml configuration files
        std::string fgmResponseTimeoutDuration = "";
        if (m_ecucfg.getStmConfigParameter(fgmResponseTimeoutDuration,
                                           ecucfg::FGM_RESPONSE_TIMEOUT_DURATION_PARAMETER_NAME,
                                           ecucfg::SHORTNAME_MACHINE, ecucfg::SHORTNAME_STM_MODULE_INSTANTIATION))
        {
            uint32_t value = 0;
            if (ToUint32(fgmResponseTimeoutDuration, value))
            {
                LOG_DEBUG() << "Loading fgmResponseTimeoutDuration value from the configuration file "
                            << fgmResponseTimeoutDuration << " seconds";
                setResponseTimeoutDuration(std::chrono::milliseconds(value * 1000));
            }
            else
            {
                LOG_ERROR() << "Converting fgmResponseTimeoutDuration value to uint32_t failed.";
            }
        }
        else
        {
            LOG_DEBUG() << "Loading fgmResponseTimeoutDuration value from the default value";
        }

        // initializer list is not used as the compiler issues warning stating that explicit constructor
        // will be used for ara::core::String while converting from initializer list to ara::core::String
        auto res = m_triggerInOut->Notifier.Update(_TGet());
        if (!res)
        {
            ara::core::ErrorCode error = res.Error();
            LOG_ERROR() << "Update failed: " << error.Message() << " [" << error.SupportData() << "]";
        }

        res = m_triggerInOut->Trigger.Update(_TSet{});
        if (!res)
        {
            ara::core::ErrorCode error = res.Error();
            LOG_ERROR() << "Update failed: " << error.Message() << " [" << error.SupportData() << "]";
        }

        // Register the Get and Set Handlers
        res = m_triggerInOut->Notifier.RegisterGetHandler(std::bind(&CTriggerInOutWrapper::handleGet, this));
        if (!res)
        {
            ara::core::ErrorCode error = res.Error();
            LOG_ERROR() << "RegisterGetHandler failed: " << error.Message() << " [" << error.SupportData() << "]";
        }

        res = m_triggerInOut->Trigger.RegisterSetHandler(
            std::bind(&CTriggerInOutWrapper::handleSet, this, std::placeholders::_1));

        if (!res)
        {
            ara::core::ErrorCode error = res.Error();
            LOG_ERROR() << "RegisterSetHandler failed: " << error.Message() << " [" << error.SupportData() << "]";
        }

        // Offer the Service interface
        res = m_triggerInOut->OfferService();
        if (res)
        {
            LOG_DEBUG() << "OfferService successful";
        }
        else
        {
            ara::core::ErrorCode error = res.Error();
            LOG_ERROR() << "OfferService failed: " << error.Message() << " [" << error.SupportData() << "]";
        }

        m_events.start();
    }

    /// @brief    Destructor
    ~CTriggerInOutWrapper() override
    {
        m_events.stop();
        m_timeoutThread.abort();

        // deregister at EH
        // since we're already dead, can't do much if deregistration fails
        static_cast<void>(m_eh.intRemoveClientAtEventHandler(*this, m_pluginName, true));
    }

    /// @brief   Accept events from stm context
    /// @param[in] f_event: Received 64-bit event
    /// @param[in] f_data : Event payload
    void acceptEventFromEh(const uint64_t f_event, const std::string& f_data) override
    {
        m_events.push(f_event, f_data);
    }

    /// @brief Handle incoming event.
    /// @param f_event  Event
    /// @param f_data   Event payload
    void handleEvent(uint64_t f_event, const std::string& f_data)
    {
        if (EV_SH_ALIVE_TOKEN == f_event)
        {
            m_eh.acceptEvent(EV_SH_ALIVE_TOKEN_RESPONSE, m_pluginName);
        }
        // Check if f_event is in m_supportedEvents.
        else if (std::find(m_supportedEvents.begin(), m_supportedEvents.end(), f_event) != m_supportedEvents.end())
        {
            LOG_DEBUG() << m_eh.getEventInfo(f_event, f_data);

            // FGM has responded. Stop timer
            m_timeoutThread.abort();
            notifyResult(f_event, f_data);
        }
        else
        {
            // Search in the miscellaneous event map
            auto iter = m_miscEventsMap.find(f_event);
            if (iter != m_miscEventsMap.end())
            {
                LOG_DEBUG() << m_eh.getEventInfo(f_event, f_data);

                // Event is configured. Forward to EH
                m_eh.acceptEvent(iter->second);
            }
            else
            {
                // Unknown event. Just ignore
            }
        }
    }

    /// @brief      Notify result to all registered ara::com clients
    /// @details    This function extracts the state and error code from the FGM event. This detail is packed in the
    ///             StateResult structure of the service interface. A notification is then sent to all the registered
    ///             ara::com clients of this interface.
    /// @param[in]  f_event : FGM event name
    /// @param[in]  f_data :  data field of FGM event
    void notifyResult(uint64_t f_event, const std::string& f_data)
    {
        if (f_data.empty())
        {
            LOG_DEBUG() << "CTriggerInOutWrapper " << m_interfaceName
                        << " is skipped because data field of event is empty";
            return;
        }

        std::vector<std::string> fgNames;
        std::string              state;
        if (!ParseFGRequestData(f_data, fgNames, state))
        {
            LOG_ERROR() << "CTriggerInOutWrapper " << m_interfaceName << " Could not parse data: " << quote(f_data);
            return;
        }

        if (fgNames.size() != 1U)
        {
            LOG_ERROR() << "CTriggerInOutWrapper " << m_interfaceName << " Expected one FG. Received "
                        << fgNames.size();
            return;
        }

        if (m_interfaceName != fgNames.front())
        {
            LOG_DEBUG() << "CTriggerInOutWrapper " << m_interfaceName << " is skipped.";
            return;
        }

        m_requestActive.clear();

        const auto iter = m_eventToErrorCode.find(f_event);
        if (iter != m_eventToErrorCode.end())
        {
            const auto errorCode = iter->second;
            if (ara::sm::FunctionGroupStateErrorSet::kSuccess == errorCode)
            {
                // State change was successful. Update local variable
                m_currState = state;
            }
            LOG_INFO() << "CTriggerInOutWrapper " << m_interfaceName << " event configured. Sending notification";
            sendUpdateNotification(state, errorCode);
        }
        else
        {
            LOG_DEBUG() << "CTriggerInOutWrapper " << m_interfaceName << " cannot map event to error code";
        }
    }

    /// @brief      Send Notifier filed update over ara::com
    /// @details    This function sends the Update notification to ara::com clients. This function is called by
    ///             notifyResult() function or directly in case an invalid state change was requested. In that
    ///             request is not forwarded to FGM
    /// @param[in]  f_state     : Requested state
    /// @param[in]  f_errorCode : Error code
    void sendUpdateNotification(const std::string& f_state, ara::sm::FunctionGroupStateErrorSet f_errorCode)
    {
        _TGet notifyResult;
        notifyResult.FGError         = f_errorCode;
        notifyResult.FGStateinResult = f_state;
        // send update
        auto res = m_triggerInOut->Notifier.Update(notifyResult);
        if (!res)
        {
            ara::core::ErrorCode error = res.Error();
            LOG_ERROR() << "Update failed: " << error.Message() << " [" << error.SupportData() << "]";
        }
    }

    /// @brief  Get the current Function Group State
    /// @return Future object containing the Current Function Group State
    ara::core::Future<_TGet> handleGet()
    {
        LOG_INFO() << "CTriggerInOutWrapper Notifier Get called for interface " << m_interfaceName;
        ara::core::Promise<_TGet> stateResultPromise;
        _TGet                     stateResult;
        // Return the current state
        stateResult.FGError         = ara::sm::FunctionGroupStateErrorSet::kSuccess;
        stateResult.FGStateinResult = m_currState;
        stateResultPromise.set_value(stateResult);
        return stateResultPromise.get_future();
    }

    /// @brief      Function to handle setter of Trigger field
    /// @details    An ara::com client uses the Set function of Trigger field of TriggerInOut Service Interface to
    ///             trigger a state change.
    ///             This function provides its implementation. All the valid states must be configured. An internal
    ///             event to FGM is triggered via EH if the received state is valid and configured
    /// @param[in]  f_newState : Requested state by the ara::com client
    /// @return     ara::core::Future<_TSet> : Future returned by the function containing the state information
    ara::core::Future<_TSet> handleSet(const _TSet& f_newState)
    {
        LOG_INFO() << "CTriggerInOutWrapper Trigger set called for interface " << m_interfaceName;
        ara::core::Promise<_TSet> triggerRet;
        triggerRet.set_value(f_newState);

        // Only allow one request at a time.
        if (m_requestActive.test_and_set())
        {
            LOG_DEBUG() << "CTriggerInOutWrapper for " << m_interfaceName << " Previous request already in progress";
            return triggerRet.get_future();
        }

        // convert Project specific state type to internal type
        const auto requestedState = convertCustomTypeToInternalType(f_newState);

        if (std::find(m_fgDataInfo.m_fgStateList.begin(), m_fgDataInfo.m_fgStateList.end(), requestedState) ==
            m_fgDataInfo.m_fgStateList.end())
        {
            LOG_DEBUG() << "CTriggerInOutWrapper for " << m_interfaceName
                        << " State not recognized. No action will be done";
            sendUpdateNotification(requestedState, ara::sm::FunctionGroupStateErrorSet::kInvalid);

            m_requestActive.clear();
            return triggerRet.get_future();
        }

        if (requestedState == m_currState)
        {
            LOG_DEBUG() << "CTriggerInOutWrapper for " << m_interfaceName
                        << " Requested state is same as current state. Do nothing and send success";
            sendUpdateNotification(requestedState, ara::sm::FunctionGroupStateErrorSet::kSuccess);
            m_requestActive.clear();
            return triggerRet.get_future();
        }

        m_requestedState = requestedState;
        const auto data  = m_interfaceName + FUNCTION_GROUP_STATE_ADD_DELIMITER + m_requestedState;

        // We ignore the case where timeout thread is already running and start() returns false.
        // It is not supposed to happen, as we have m_requestActive to guard it and there is also
        // little we can do to react on it. An error trace is already being generated by start().
        static_cast<void>(
            m_timeoutThread.start(m_responseTimeoutDuration, std::bind(&CTriggerInOutWrapper::onTimeout, this)));

        m_eh.acceptEvent(EV_EH_SET_FG_STATE, data);

        return triggerRet.get_future();
    }

    /// @brief      Function to set the default state of the Function Group at its initialization
    /// @details    Use this function to specify a default state for a Function Group when it is initialized. Depdending
    ///             on the Project the default state could change
    /// @param[in]  f_state : Default state of the Function Group
    void setDefaultFunctionGroupState(const std::string& f_state)
    {
        m_currState = f_state;
    }

    /// @brief      Function to configure the m_miscEventsMap map
    /// @details    This function configures the miscellaneous events. They are translated to an internal event and
    /// forwarded
    /// @param[in]  f_miscEvents : A map of miscellaneous events translated to an internal event
    void configureMiscEvents(std::map<uint64_t, uint64_t>&& f_miscEvents)
    {
        m_miscEventsMap = f_miscEvents;
    }

    /// @brief      Configure list of supported FGM events
    /// @details    This function configures the list of supported FGM events. An FGM event notifies the result of a
    ///             requested state change
    /// @param[in]  f_supportedEvents : List of supported FGM events
    void configureSupportedEvents(std::vector<uint64_t>&& f_supportedEvents)
    {
        m_supportedEvents = f_supportedEvents;
    }

    /// @brief      Function to configure the m_eventToErrorCode map
    /// @details    This function configures the error code of event. Event are translated to an error code of event
    /// forwarded
    /// @param[in]  f_eventToErrorCode : A map of events translated to an error code of event
    void configureEventToErrorCode(eventToErrorCode_t&& f_eventToErrorCode)
    {
        m_eventToErrorCode = f_eventToErrorCode;
    }

    void configureFGDataInfo(const ecucfg::FunctionGroupInfo& f_fgDataInfo)
    {
        m_fgDataInfo = f_fgDataInfo;
    }

    /// @brief      Function to convert ara::com specific state type to std::string
    /// @details    This function converts state represented as an ara::com type (int8_t array for example) to
    ///             std::string type
    /// @param[in]  f_state : state of custom type
    /// @return     state respresented as std::string
    static std::string convertCustomTypeToInternalType(const _TSet& f_state)
    {
        std::string str;
        static_cast<void>(std::copy(f_state.begin(), f_state.end(), back_inserter(str)));
        return str;
    }

    /// @brief      Function that is called when a request times out.
    /// @details    This function clears the single-request guard flag and sends an error notification to the client.
    void onTimeout()
    {
        LOG_DEBUG() << "CTriggerInOutWrapper for " << m_interfaceName
                    << " No response received from FGM. Sending failed notification";
        m_requestActive.clear();  // reset the predicate
        // send error notification
        sendUpdateNotification(m_requestedState, ara::sm::FunctionGroupStateErrorSet::kFailed);
    }

    /// @brief              Set maximum wait duration for a response.
    /// @param f_duration   New Duration
    void setResponseTimeoutDuration(std::chrono::milliseconds f_duration)
    {
        m_responseTimeoutDuration = f_duration;
    }

protected:
    // Object of the skeleton class
    std::unique_ptr<_TSkeleton> m_triggerInOut;

private:
    //! Reference to event handler interface
    CIEventHandler& m_eh;
    //! Reference to config manager handler interface
    const ecucfg::CIConfigManager& m_ecucfg;
    //! Event Handling object
    CEventLoop m_events;
    // ! Map of event to error code of event
    eventToErrorCode_t m_eventToErrorCode;
    // ! The information of FG
    ecucfg::FunctionGroupInfo m_fgDataInfo;
    //! Service interface name
    std::string m_interfaceName;
    //! Current state
    std::string m_currState;
    //! Requested state
    std::string m_requestedState;
    // List of events supported for handling
    std::vector<uint64_t> m_supportedEvents;
    //! Flag to denote an active state change request
    std::atomic_flag m_requestActive;
    //! Map for miscellaneous events. These are directly forwarded
    std::map<uint64_t, uint64_t> m_miscEventsMap;
    //! Maximum time to wait for a response
    std::chrono::milliseconds m_responseTimeoutDuration = ecucfg::FGM_RESPONSE_TIMEOUT_DURATION_DEFAULT_VALUE;
    //! Unique name of the plugin
    std::string m_pluginName;
    //! Thread waiting for response timeout.
    CTimeoutThread m_timeoutThread;
};

}  // namespace eh
}  // namespace stm
}  // namespace vrte
}  // namespace bosch

#endif  // TRIGGERINOUTWRAPPER_HPP_INCLUDED
