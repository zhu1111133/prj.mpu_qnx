

#ifndef COM_BOSCH_WAVE3_CALIBRATION_CALIBRATIONINTERFACE_S2S_MAPPING_HPP_INCLUDED
#define COM_BOSCH_WAVE3_CALIBRATION_CALIBRATIONINTERFACE_S2S_MAPPING_HPP_INCLUDED


#include "ara/com/types.h"
#include "e2e/E2EFactory.hpp"
#include "e2e/E2EProfiles.hpp"
#include "s2s/s2s_e2e_factory.hpp"
#include "s2s/s2s_types.hpp"
#include "s2s/s2s_validation.hpp"

namespace com {
namespace bosch {
namespace wave3 {
namespace calibration {






static const std::map<std::tuple<uint32_t, uint32_t, uint32_t>, std::vector<std::string>> serviceInstanceToSignalMapping_CalibrationInterface = {
};

static const std::map<std::string, ::com::s2s::ISignal> iSignals_CalibrationInterface = {
};

static const std::map<std::string, ::com::s2s::ISignalGroup> iSignalGroups_CalibrationInterface = {
};

static const std::vector<::com::s2s::IPdu> iSignalIPdus_CalibrationInterface = {
};

static inline ::com::s2s::S2SEventConfig getS2SEventConfig_CalibrationInterface(uint16_t instanceId, const uint32_t eventId)
{
    
    const uint32_t serviceId = 20U;

    return ::com::s2s::getAndValidateEventConfig(serviceId, instanceId, eventId, serviceInstanceToSignalMapping_CalibrationInterface, iSignals_CalibrationInterface, iSignalGroups_CalibrationInterface, iSignalIPdus_CalibrationInterface);
}

static inline std::vector<::com::s2s::S2SE2EProtectorConfig> getS2SE2EProtectorConfigs_CalibrationInterface(uint16_t instanceId, const uint32_t eventId)
{
    std::vector<::com::s2s::S2SE2EProtectorConfig> protectorConfigs;
    const uint32_t serviceId = 20U;

    auto eventSignalsMap = serviceInstanceToSignalMapping_CalibrationInterface.find(std::make_tuple(serviceId, instanceId, eventId));
    const ::com::s2s::IPdu* eventPdu = nullptr;
    if (eventSignalsMap != serviceInstanceToSignalMapping_CalibrationInterface.end())
    {
        eventPdu = ::com::s2s::getPdu(eventSignalsMap->second, iSignalIPdus_CalibrationInterface);
    }

    if (eventPdu != nullptr)
    {
        for (uint32_t i = 0U; i < eventPdu->e2eConfigs.size(); i++)
        {
            auto protector = ::com::s2s::getProtector(eventPdu->e2eConfigs[i]);
            if (protector != nullptr)
            {
                ::com::s2s::S2SE2EProtectorConfig config;
                config.startPosition = eventPdu->e2eConfigs[i].startPosition;
                config.length = eventPdu->e2eConfigs[i].length;
                config.protector.reset(std::move(protector));
                protectorConfigs.push_back(std::move(config));
            }
        }
    }
    return protectorConfigs;
}

static inline std::vector<::com::s2s::S2SE2ECheckerConfig> getS2SE2ECheckerConfigs_CalibrationInterface(uint16_t instanceId, const uint32_t eventId)
{
    std::vector<::com::s2s::S2SE2ECheckerConfig> checkerConfigs;
    const uint32_t serviceId = 20U;

    auto eventSignalsMap = serviceInstanceToSignalMapping_CalibrationInterface.find(std::make_tuple(serviceId, instanceId, eventId));
    const ::com::s2s::IPdu* eventPdu = nullptr;
    if (eventSignalsMap != serviceInstanceToSignalMapping_CalibrationInterface.end())
    {
        eventPdu = ::com::s2s::getPdu(eventSignalsMap->second, iSignalIPdus_CalibrationInterface);
    }

    if (eventPdu != nullptr)
    {
        for (uint32_t i = 0U; i < eventPdu->e2eConfigs.size(); i++)
        {
            auto checker = ::com::s2s::getChecker(eventPdu->e2eConfigs[i]);
            if (checker != nullptr)
            {
                ::com::s2s::S2SE2ECheckerConfig config;
                config.startPosition = eventPdu->e2eConfigs[i].startPosition;
                config.length = eventPdu->e2eConfigs[i].length;
                config.checker.reset(std::move(checker));
                checkerConfigs.push_back(std::move(config));
            }
        }
    }
    return checkerConfigs;
}


} // namespace calibration
} // namespace wave3
} // namespace bosch
} // namespace com

#endif // SERVICE_CALIBRATIONINTERFACE_S2S_MAPPING_HPP_INCLUDED
