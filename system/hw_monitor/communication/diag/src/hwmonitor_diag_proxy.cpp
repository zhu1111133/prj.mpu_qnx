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
/// @file      hwmonitor_diag_proxy.hpp
/// @brief     Ecu State Error
/// @copyright Robert Bosch GmbH 2018-2022
//
//=============================================================================

#include "Log.h"
#include "hwmonitor_diag_proxy.hpp"

#include <chrono>
#include <atomic>


namespace bosch {
namespace hwmonitor {

CommuClient::CommuClient()
    : HWMObject{"Cpumonitor_diag"}
    , m_SocEventData_Proxy{nullptr}
{
    // PRQA S 3881,2008,1724,4117 EOF
    ara::com::InstanceIdentifier l_instance("1");
    // Declaration of find service handler as lambda
    auto l_handler = [&]( ara::com::ServiceHandleContainer<rb::diag::proxy::Svi_SocEventDataProxy::HandleType> f_container, \
                          ara::com::FindServiceHandle f_handle)
    {
        // ignore not used f_handle parameter to avoid compiler warning
        std::ignore = f_handle;
        // iterate through the container, we only expect one "1" instance
        for (auto item : f_container)
        {
            LogI() << "Found Service Instance Id: 1";
            // we only expect take the first instance
            std::shared_ptr<rb::diag::proxy::Svi_SocEventDataProxy> proxy;
            proxy = std::make_shared<rb::diag::proxy::Svi_SocEventDataProxy>(item);

            // publish proxy reference to eventRx thread but only m_SocEventData_Proxy is nullptr
            if (std::atomic_load(&m_SocEventData_Proxy) == nullptr)
            {
                LogI() << "[Svi_SocEventDataProxy] Init():service found";
                std::atomic_store(&m_SocEventData_Proxy, proxy);
            }
            else
            {
                LogI() << "Ignore Svi_SocEventDataProxy for Service Instance Id: 1, it was already set";
            }
#ifndef UNITTEST
            break;
#endif
        }
    };

    LogI() << "Svi_SocEventDataProxy Start find service for Instance Id: 1";

    std::ignore = rb::diag::proxy::Svi_SocEventDataProxy::StartFindService(l_handler, l_instance);

}

void CommuClient::setEventStatus(EventID_type eventId, EventStatus_type eventStatus)
{
    if (m_SocEventData_Proxy != nullptr)
    {
        LogI() << "ECU State eventid:" << std::to_string(static_cast<uint16_t>(eventId));
        LogI() << "ECU State eventStatus:" << std::to_string(static_cast<uint8_t>(eventStatus));

        static_cast<void>(m_SocEventData_Proxy->setEventStatus(eventId, eventStatus));
    }
    else
    {
        LogE() << "Svi_SocEventDataProxy nullptr!";
    }
}

}  // namespace hwmonitor
}  // namespace bosch
