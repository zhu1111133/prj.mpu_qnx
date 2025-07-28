// =============================================================================
//  C O P Y R I G H T
// -----------------------------------------------------------------------------
//  Copyright (c) 2021 by Robert Bosch GmbH. All rights reserved.
//
//  This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
//  distribution is an offensive act against international law and may be
//  prosecuted under federal law. Its content is company confidential.
// =============================================================================

#include "TimeBaseConfiguration.h"

namespace ara {
namespace tsync {

TimeBaseConfiguration& TimeBaseConfiguration::GetInstance() noexcept {
    static TimeBaseConfiguration instance;

    return instance;
}

void TimeBaseConfiguration::AddConfigData(const TimeBaseConfigData& configData) noexcept {
    _configurations[configData.name] = configData;
}

const TimeBaseConfigData& TimeBaseConfiguration::GetConfigData(
    const ara::core::InstanceSpecifier& instanceSpecifier) const noexcept {
    static TimeBaseConfigData defaultConfigData;
    ara::core::String configName(instanceSpecifier.ToString());
    std::cout << "looking for config with name " << configName << "\n";

    auto it = _configurations.find(configName);
    if (it != _configurations.end()) {
        std::cout << "found config with name " << configName << "\n";
        return it->second;
    }

    std::cout << "config with name " << configName << " not found.\n";
    return defaultConfigData;
}

const TimeBaseConfigData& TimeBaseConfiguration::GetConfigData(ara::core::StringView name) const noexcept {
    static TimeBaseConfigData defaultConfigData;
    auto it = _configurations.find(ara::core::String(name));

    if (it != _configurations.end()) {
        return it->second;
    }

    return defaultConfigData;
}

TimeBaseConfiguration::iterator TimeBaseConfiguration::begin() {
    return _configurations.begin();
}

TimeBaseConfiguration::const_iterator TimeBaseConfiguration::cbegin() const {
    return _configurations.cbegin();
}

TimeBaseConfiguration::iterator TimeBaseConfiguration::end() {
    return _configurations.end();
}

TimeBaseConfiguration::const_iterator TimeBaseConfiguration::cend() const {
    return _configurations.cend();
}

std::size_t TimeBaseConfiguration::size() const {
    return _configurations.size();
}

}  // namespace tsync
}  // namespace ara
