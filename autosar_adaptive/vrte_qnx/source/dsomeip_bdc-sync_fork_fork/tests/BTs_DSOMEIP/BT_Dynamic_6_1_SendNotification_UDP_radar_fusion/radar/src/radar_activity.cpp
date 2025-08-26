//=============================================================================
//  C O P Y R I G H T
//-----------------------------------------------------------------------------
//  Copyright (c) 2021-2022 by DENSO CORPORATION. All rights reserved.
//
//  This file is property of DENSO CORPORATION. Any unauthorized copy, use or
//  distribution is an offensive act against international law and may be
//  prosecuted under federal law. Its content is company confidential.
//=============================================================================

#include "radar_activity.h"

#include "ara/core/future.h"
#include "ara/log/sync.h"

#include <cstdlib>
#include <cstring>
#include <stdint.h>

namespace radar
{
using std::this_thread::sleep_for;

radarImp::~radarImp()
{
    m_finished = true;
    if (m_worker.joinable())
    {
        m_worker.join();
    }
}

ara::core::Future<aubist::com_app::OutputMyMethod> radarImp::MyMethod(const uint64_t input) {
    std::cout << "Responding to method" << std::endl;
    struct aubist::com_app::OutputMyMethod output{static_cast<uint64_t>(input + 1)};
    // Set the promise value.
    ara::core::Promise<aubist::com_app::OutputMyMethod> promise;
    promise.set_value(std::move(output));
    return promise.get_future();
}

RadarActivity::RadarActivity(ara::core::String logPrefix)
    : m_logPrefix(logPrefix),
      m_pLogger(&(ara::log::CreateLogger("ACTIVITY", "radar's RadarActivity class", ara::log::LogLevel::kVerbose)))
{
    ara::com::InstanceIdentifier l_instance("SOMEIP:10");
    m_skeleton.reset(new radarImp(l_instance));

    m_pLogger->LogDebug() << m_logPrefix.c_str() << std::string("object address") << this;
}

RadarActivity::~RadarActivity()
{
    m_skeleton.reset(nullptr);
}

ara::core::Future<std::uint32_t> RadarActivity::getUpdateRate()
{
    m_update_rate = 0x00112233; // m_ud_0_100(m_rand_eng);

    ara::core::Promise<std::uint32_t> promise;
    promise.set_value(std::move(m_update_rate));
    return promise.get_future();
}

ara::core::Future<std::uint16_t> RadarActivity::getRearObjectDistance()
{
    std::uint16_t distance = 0x0011; // m_ud_0_50(m_rand_eng);

    ara::core::Promise<std::uint16_t> promise;
    promise.set_value(std::move(distance));
    return promise.get_future();
}

ara::core::Future<std::uint32_t> RadarActivity::setUpdateRate(std::uint32_t field)
{
    m_update_rate = field;

    ara::core::Promise<std::uint32_t> promise;
    promise.set_value(std::move(field));
    return promise.get_future();
}

ara::core::Future<std::uint16_t> RadarActivity::setObjectDetectionLimit(std::uint16_t field)
{
    m_object_limit = field;

    ara::core::Promise<std::uint16_t> promise;
    promise.set_value(std::move(field));
    return promise.get_future();
}

void RadarActivity::init()
{
    m_pLogger->LogInfo() << m_logPrefix.c_str() << std::string("enter init()");

    // Init cached version of the Update Rate field.
    this->m_update_rate = 0;

    // Register Field Getters.
    m_skeleton->UpdateRate.RegisterGetHandler([this]() { return this->getUpdateRate(); });

    m_skeleton->RearObjectDistance.RegisterGetHandler([this]() { return this->getRearObjectDistance(); });

    // Register Field Setters.
    m_skeleton->UpdateRate.RegisterSetHandler([this](const std::uint32_t& val) { return this->setUpdateRate(val); });

    m_skeleton->ObjectDetectionLimit.RegisterSetHandler(
        [this](const std::uint16_t& val) { return this->setObjectDetectionLimit(val); });

    // Initialize Fields Values before Offering Service.
    m_skeleton->UpdateRate.Update(0);
    m_skeleton->FrontObjectDistance.Update(0);
    m_skeleton->RearObjectDistance.Update(0);
    m_skeleton->ObjectDetectionLimit.Update(0);

    m_skeleton->OfferService();
}

void RadarActivity::deinit()
{
    m_pLogger->LogInfo() << ara::core::StringView(m_logPrefix.c_str()) << ara::core::StringView("enter deinit()");

    sleep_for(std::chrono::milliseconds(32));
    // StopOfferService
    m_skeleton->StopOfferService();
}

void RadarActivity::flush()
{
    (m_pLogger->LogError()).Flush();
    (m_pLogger->LogInfo()).Flush();
    (m_pLogger->LogDebug()).Flush();
    (m_pLogger->LogVerbose()).Flush();
    ara::log::Sync();
}

void RadarActivity::act()
{
    // Enable below if events needed for debugging.
    // m_pLogger->LogInfo() << m_logPrefix.c_str() << std::string("radar waiting for command");

    // static uint8_t i = 0;
    // {
    //     auto allocation_result = m_skeleton->brakeEvent.Allocate();
    //     if (!allocation_result)
    //     {
    //         m_pLogger->LogError() << m_logPrefix.c_str()
    //                               << "brakeEvent allocation failed with error: " << allocation_result.Error();
    //     }
    //     else
    //     {
    //         auto l_sampleRadar = std::move(allocation_result).Value();

    //         // write data
    //         l_sampleRadar->active = true;
    //         for (auto k = 0x10; k < 0x50; k += 0x10)
    //         {
    //             l_sampleRadar->objectVector.push_back(static_cast<uint8_t>(k));
    //         }
    //         l_sampleRadar->objectVector.push_back(i);

    //         // send sample
    //         auto send_result = m_skeleton->brakeEvent.Send(std::move(l_sampleRadar));
    //         if (send_result)
    //         {
    //             m_pLogger->LogDebug() << m_logPrefix.c_str() << "brakeEvent sent";
    //         }
    //         else
    //         {
    //             m_pLogger->LogError() << m_logPrefix.c_str()
    //                                   << "brakeEvent.Send failed with error: " << send_result.Error();
    //         }
    //         i++;
    //     }
    // }

    // {
    //     auto allocation_result = m_skeleton->parkingBrakeEvent.Allocate();
    //     if (!allocation_result)
    //     {
    //         m_pLogger->LogError() << m_logPrefix.c_str()
    //                               << "parkingBrakeEvent allocation failed with error: " << allocation_result.Error();
    //     }
    //     else
    //     {
    //         auto l_sampleRadar = std::move(allocation_result).Value();

    //         // write data
    //         l_sampleRadar->active = true;
    //         for (auto k = 0x10; k < 0x50; k += 0x10)
    //         {
    //             l_sampleRadar->objectVector.push_back(static_cast<uint8_t>(k));
    //         }
    //         l_sampleRadar->objectVector.push_back(i);

    //         // send sample
    //         auto send_result = m_skeleton->parkingBrakeEvent.Send(std::move(l_sampleRadar));
    //         if (send_result)
    //         {
    //             m_pLogger->LogDebug() << m_logPrefix.c_str() << "parkingBrakeEvent sent";
    //         }
    //         else
    //         {
    //             m_pLogger->LogError() << m_logPrefix.c_str()
    //                                   << "parkingBrakeEvent.Send failed with error: " << send_result.Error();
    //         }
    //         i++;
    //     }
    // }

    // flush();
}
} // namespace radar
