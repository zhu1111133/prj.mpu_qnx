#include "ara/core/future.h"

#include "radar_activity.h"

#include <stdint.h>
#include <cstdlib>
#include <cstring>

namespace radar {

RadarActivity::RadarActivity(ara::core::String logPrefix) :
     m_logPrefix(logPrefix),
     m_pLogger(&(ara::log::CreateLogger("ACTIVITY", "radar's RadarActivity class", ara::log::LogLevel::kVerbose))) {
	ara::com::InstanceIdentifier l_instance("19");
    m_skeleton.reset(new radarImp(l_instance));

    m_pLogger->LogDebug() << m_logPrefix.c_str()
                         << std::string("object address")
                         << this;
}

RadarActivity::~RadarActivity() {
    m_skeleton.reset(nullptr);
}

void RadarActivity::init() {
    m_pLogger->LogInfo() << m_logPrefix.c_str()
                         << std::string("enter init()");

    // Offering Service.
    m_skeleton->OfferService();
}

void RadarActivity::deinit() {
    m_pLogger->LogInfo() << ara::core::StringView(m_logPrefix.c_str())
                         << ara::core::StringView("enter deinit()");

    // StopOfferService
    m_skeleton->StopOfferService();
}

void RadarActivity::act() {
    m_pLogger->LogInfo() << m_logPrefix.c_str()
                         << std::string("radar");

    static uint8_t i = 0;

    // same for empty event
    auto allocation_result = m_skeleton->emptyEvent.Allocate();
    if (!allocation_result) {
        m_pLogger->LogError() << "EmptyEvent allocation failed with error: " << allocation_result.Error();
    } else {
        auto l_sampleEmptyEvent = std::move(allocation_result).Value();
        // send sample
        auto send_result = m_skeleton->emptyEvent.Send(std::move(l_sampleEmptyEvent));
        if (send_result) {
            m_pLogger->LogInfo() << "EmptyEvent sent";
        } else {
            m_pLogger->LogError() << "EmptyEvent.Send failed with error: " << send_result.Error();
        }
    }

    i++;

    (m_pLogger->LogInfo()).Flush();
    (m_pLogger->LogDebug()).Flush();
    (m_pLogger->LogVerbose()).Flush();
}
}  // namespace radar
