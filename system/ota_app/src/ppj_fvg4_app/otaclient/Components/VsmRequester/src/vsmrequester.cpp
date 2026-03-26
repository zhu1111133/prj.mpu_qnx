

/// ==============================================================================
/// C O P Y R I G H T
/// ------------------------------------------------------------------------------
/// Copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
///
/// The reproduction, distribution and utilization of this file as
/// well as the communication of its contents to others without express
/// authorization is prohibited. Offenders will be held liable for the
/// payment of damages. All rights reserved in the event of the grant
/// of a patent, utility model or design.
/// ==============================================================================

/// @file         src/app/otaclient/Components/VsmRequester/vsmrequester.cpp
/// @brief
/// @copyright    Robert Bosch GmbH 2022
/// @author       XQU7SGH
/// @version
/// @remarks

#include "vsmrequester.hpp"
#include "commonconst.hpp"

/* PRQA S 2442,5003 EOF */
// PRQA S 3722 EOF # 3722 implicit type conversion in function call

namespace bosch
{
namespace bsw
{
namespace otaclient
{
using result_type = ::ara::core::future_status;
/* PRQA S 2009 EOF #RB_DEVIATION_PJ-W3_qacpp_2009 */
ara::core::String ToString(const SafetyConditionsVectorType& conditions)
{
    ara::core::String ret = "[";
    if (!conditions.empty()) {
        auto it = conditions.cbegin();
        ret += (*it);
        for (++it; it != conditions.cend(); ++it) { /* PRQA S 3360 EOF #RB_DEVIATION_PJ-W3_qacpp_3360 */
            ret += ", " + (*it);
        }
    }
    return ret + "]";
}

ara::core::String ToString(const SafetyStatesVectorType& states)
{
    /* PRQA S 2328 EOF # RB_DEVIATION_PJ-W3_qacpp_2328 */
    ara::core::String ret = "[";
    if (!states.empty()) {
        auto it = states.cbegin();
        switch (*it) {
        case SafetyStatesType::Safe: {
            ret += "Safe";
            break;
        }
        case SafetyStatesType::NotSafe: {
            ret += "NotSafe";
            break;
        }
        case SafetyStatesType::NotSupported: {
            ret += "NotSupported";
            break;
        }
        default: {
            ret += "Unknown";
            break;
        }
        }
        for (++it; it != states.cend(); ++it) {
            ret += ", ";
            switch (*it) {
            case SafetyStatesType::Safe: {
                ret += "Safe";
                break;
            }
            case SafetyStatesType::NotSafe: {
                ret += "NotSafe";
                break;
            }
            case SafetyStatesType::NotSupported: {
                ret += "NotSupported";
                break;
            }
            default: {
                ret += "Unknown";
                break;
            }
            }
        }
    }
    return ret + "]";
}

VsmRequester::VsmRequester(ComponentParameterRef& paraRef, Event::Ptr eventPtr)
    : EventService{std::move(eventPtr), "VsmRequester"}
    , RequesterBase{paraRef.log, ota_const::VSM_PROXY_NAME}
    , m_safetyConditions{{""}}
    , m_safetyState{SafetyStatesType::NotSupported}
    , m_paraRef{paraRef}
{
    Log_Debug(m_paraRef.log) << "create VsmRequester";
}
/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
void VsmRequester::init()
{
    Log_Info(m_paraRef.log) << "[VSM APP] Enter Init().";

    {
        /* coverity[UNINIT] SYSSW_V_UNINIT_01: ara::com::InstanceIdentifier is fully initialized from valid std::string per AUTOSAR AP spec. */
        const ara::com::InstanceIdentifier instance_("6230");
        Log_Info(m_paraRef.log) << "[VSM APP] Finding service for instance(" << instance_.ToString() << ")... ";
        /* coverity[UNINIT] SYSSW_V_UNINIT_01: ara::com::InstanceIdentifier is fully initialized from valid std::string per AUTOSAR AP spec. */
        const auto FindServiceResult = ::ara::ucm::pkgmgr::proxy::VehicleStateManagerProxy::FindService(instance_);

        if (FindServiceResult.HasValue()) {
            auto l_handlelist = FindServiceResult.Value();

            Log_Info(m_paraRef.log) << "[VSM APP] Finding service...: " << l_handlelist.size();

            if (0u != l_handlelist.size()) {
                const std::lock_guard<std::mutex> lock(mutex);
                for (auto& l_instance : l_handlelist) {
                    Log_Info(m_paraRef.log) << "[VSM APP] Instance: " << l_instance.GetInstanceId().ToString();
                    if (instance_ == l_instance.GetInstanceId()) {
                        Log_Info(m_paraRef.log) << "[VSM APP] Instance match";
                        if (nullptr == m_araproxy) {
                            m_araproxy = std::make_shared<::ara::ucm::pkgmgr::proxy::VehicleStateManagerProxy>(l_instance);
                            Log_Info(m_paraRef.log) << "[VSM APP] Created ara proxy";
                        }
                        std::ignore = m_araproxy->SafetyConditions.SetReceiveHandler(
                            std::bind(&VsmRequester::safetyConditionsSubscription, this));
                        std::ignore = m_araproxy->SafetyConditions.Subscribe(10);
                    }
                }
            }
        }
        else {
            Log_Warn(m_paraRef.log) << "Not FindService by instanceID (6230)";
        }
        InfoL << "[VSM APP] End Init().";
    }
}

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
void VsmRequester::start()
{
    EventService::start();
    Log_Debug(m_paraRef.log) << "start";
    init();
    if (waitForProxyReady(5)) {
        Log_Info(m_paraRef.log) << "vsm provider is ready";
    }
    else {
        Log_Warn(m_paraRef.log) << "vsm is not ready";
    }
}
/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
void VsmRequester::stop()
{
    EventService::stop();
    Log_Debug(m_paraRef.log) << "stop";
    unregisterService();
}
/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
void VsmRequester::safetyConditionsSubscription()
{
    const auto result = m_araproxy->SafetyConditions.GetNewSamples(
        [this](::ara::com::internal::SamplePtr<SafetyConditionsVectorType const> samples) {  // PRQA S 1724 # RB_DEVIATION_PJ-W3_rcma_1724
            this->m_safetyConditions = (*samples);

            Log_Info(m_paraRef.log) << "[VSM APP] received  SafetyConditions: " << ToString(this->m_safetyConditions);

            this->m_safetyState.resize(this->m_safetyConditions.size());
            for (auto& element : this->m_safetyState) {
                const auto it = std::find(this->m_safetyConditions.begin(), this->m_safetyConditions.end(), "notSafe");
                if (it != this->m_safetyConditions.end()) {
                    element = SafetyStatesType::NotSafe;
                    break;
                }
                const auto it2 = std::find(this->m_safetyConditions.begin(), this->m_safetyConditions.end(), "notSupported");
                if (it2 != this->m_safetyConditions.end()) {
                    element = SafetyStatesType::NotSupported;
                    break;
                }
                element = SafetyStatesType::Safe;
            }
            sendSafetyState();
        },
        1);
    std::ignore = result;
}
void VsmRequester::sendSafetyState() const
{
    Log_Info(m_paraRef.log) << "[VSM APP] sending SafetyState: " << ToString(m_safetyState);

    const result_type result = m_araproxy->SafetyState(m_safetyState).wait_for(std::chrono::seconds(1));

    //if (result != result_type::kReady) {
    if (result != result_type::ready) {
        std::cout << "[VSM APP] failed to send SafetyState (timeout)";
    }
}
}  // namespace otaclient
}  // namespace bsw
}  // namespace bosch
