//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2021-2022 by DENSO CORPORATION. All rights reserved.
//
// This file is property of DENSO CORPORATION. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

#include "radar_activity.h"

#include "ara/core/future.h"

#include <cstdlib>
#include <cstring>
#include <stdint.h>

using namespace std::chrono_literals;

namespace radar
{

RadarActivity::RadarActivity(ara::core::String logPrefix) : m_logPrefix(logPrefix)
{
    ara::com::InstanceIdentifier l_instance("SOMEIP:19");
    m_skeleton.reset(new radarImp<aubist::com_app::skeleton::RadarSwcInterfaceSkeleton>(l_instance));

    ara::com::InstanceIdentifier l_instance2("SOMEIP:18");
    m_skeleton2.reset(new radarImp<aubist::com_app::skeleton::RadarSwcInterface3Skeleton>(l_instance2));

    m_pLogger->LogDebug() << m_logPrefix.c_str() << std::string("object address") << this;
}

RadarActivity::~RadarActivity()
{
    m_skeleton.reset(nullptr);
    m_skeleton2.reset(nullptr);
}

void RadarActivity::init()
{
    m_pLogger->LogInfo() << m_logPrefix.c_str() << std::string("enter init()");

    // Offering Service.
    m_skeleton->OfferService();
    m_skeleton2->OfferService();
}

void RadarActivity::deinit()
{
    m_pLogger->LogInfo() << ara::core::StringView(m_logPrefix.c_str()) << ara::core::StringView("enter deinit()");
    m_skeleton->StopOfferService();
    m_skeleton2->StopOfferService();
    std::this_thread::sleep_for(std::chrono::milliseconds(32));
}

void RadarActivity::flushLogger()
{
    (m_pLogger->LogInfo()).Flush();
    (m_pLogger->LogDebug()).Flush();
    (m_pLogger->LogVerbose()).Flush();
    (m_pLogger->LogError()).Flush();
    ara::log::Sync();
}

void RadarActivity::act()
{
    // Give enough time to gateway to send SubscribeACk after receive Subscribe/StopSubscribe from scapy app
    std::this_thread::sleep_for(std::chrono::seconds(15));
    static std::once_flag send_brake_event;
    m_pLogger->LogInfo() << m_logPrefix.c_str() << std::string("radar");
    static uint8_t i = 0;
    std::call_once(send_brake_event, [&]() {
        {
            m_pLogger->LogError() << m_logPrefix.c_str() << "I'm sending brake Event for both interfaces: ";
            auto allocation_result = m_skeleton->brakeEvent.Allocate();
            if (!allocation_result)
            {
                m_pLogger->LogError() << m_logPrefix.c_str()
                                      << "brakeEvent allocation failed with error: " << allocation_result.Error();
            }
            else
            {
                auto l_sampleRadar = std::move(allocation_result).Value();

                // write data
                l_sampleRadar->active = true;
                l_sampleRadar->objectVector.push_back(0x10);
                l_sampleRadar->objectVector.push_back(0x20);
                l_sampleRadar->objectVector.push_back(0x30);
                l_sampleRadar->objectVector.push_back(0x40);
                l_sampleRadar->objectVector.push_back(i);

                // send sample
                auto send_result = m_skeleton->brakeEvent.Send(std::move(l_sampleRadar));
                if (send_result)
                {
                    m_pLogger->LogDebug() << m_logPrefix.c_str() << "brakeEvent sent";
                }
                else
                {
                    m_pLogger->LogError()
                        << m_logPrefix.c_str() << "brakeEvent.Send failed with error: " << send_result.Error();
                }
            }
            i++;
        }

        auto allocation_result = m_skeleton2->brakeEvent.Allocate();
        if (!allocation_result)
        {
            m_pLogger->LogError() << "skel2: Could not allocate sample!";
        }
        else
        {
            auto l_sampleRadar = std::move(allocation_result).Value();

            // write data
            l_sampleRadar->active = true;
            l_sampleRadar->objectVector.push_back(0x10);
            l_sampleRadar->objectVector.push_back(0x20);
            l_sampleRadar->objectVector.push_back(0x30);
            l_sampleRadar->objectVector.push_back(0x40);
            l_sampleRadar->objectVector.push_back(i);

            // send sample
            auto send_result = m_skeleton2->brakeEvent.Send(std::move(l_sampleRadar));
            if (!send_result.HasValue())
            {
                m_pLogger->LogError() << "skel2: brakeEvent.Send failed with error: " << send_result.Error();
            }
            else
            {
                m_pLogger->LogError() << "skel2: sent brakeEvent";
            }
        }
        i++;
    });
}
} // namespace radar
