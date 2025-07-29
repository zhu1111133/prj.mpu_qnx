// =============================================================================================
//  C O P Y R I G H T
// ---------------------------------------------------------------------------------------------
//  Copyright (c) 2021-2024 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as well as the communication of
// its contents to others without express authorization is prohibited. Offenders will be held
// liable for the payment of damages. All rights reserved in the event of the grant of a patent,
// utility model or design.
// =============================================================================================
#include "daemon/TimeBaseConfiguration.h"

using ara::core::Array;
using ara::core::InstanceSpecifier;
using ara::core::Map;
using ara::core::Optional;
using ara::core::String;
using ara::core::StringView;

namespace ara {
namespace tsync {

TimeBaseConfiguration& TimeBaseConfiguration::GetInstance() noexcept {
    static TimeBaseConfiguration instance;

    return instance;
}

void TimeBaseConfiguration::AddConfigData(const TimeBaseConfigData& config_data) noexcept {
    configurations_[config_data.timebase_name] = config_data;
}

Optional<TimeBaseConfigData> TimeBaseConfiguration::GetConfigData(
    const ara::core::InstanceSpecifier& instance_specifier) const noexcept {
    String config_name(instance_specifier.ToString());
    std::cout << "looking for config with name " << config_name << "\n";

    auto it = configurations_.find(config_name);
    if (it != configurations_.end()) {
        std::cout << "found config with name " << config_name << "\n";
        return Optional<TimeBaseConfigData>(it->second);
    }

    std::cout << "config with name " << config_name << " not found.\n";
    return Optional<TimeBaseConfigData>();
}

Optional<TimeBaseConfigData> TimeBaseConfiguration::GetConfigData(ara::core::StringView name) const noexcept {
    auto it = configurations_.find(ara::core::String(name));

    if (it != configurations_.end()) {
        return Optional<TimeBaseConfigData>(it->second);
    }

    return Optional<TimeBaseConfigData>();
}

void TimeBaseConfiguration::Clear() {
    configurations_.clear();
}

TimeBaseConfiguration::iterator TimeBaseConfiguration::begin() {
    return configurations_.begin();
}

TimeBaseConfiguration::const_iterator TimeBaseConfiguration::cbegin() const {
    return configurations_.cbegin();
}

TimeBaseConfiguration::iterator TimeBaseConfiguration::end() {
    return configurations_.end();
}

TimeBaseConfiguration::const_iterator TimeBaseConfiguration::cend() const {
    return configurations_.cend();
}

std::size_t TimeBaseConfiguration::size() const {
    return configurations_.size();
}

}  // namespace tsync
}  // namespace ara
