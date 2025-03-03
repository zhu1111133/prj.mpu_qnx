// =================================================================================
//  C O P Y R I G H T
// ---------------------------------------------------------------------------------
//  Copyright (c) 2021-2024 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
//  This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
//  distribution is an offensive act against international law and may be
//  prosecuted under federal law. Its content is company confidential.
// =================================================================================
#ifndef ARA_TSYNC_TIMEBASECONFIGURATION_H_
#define ARA_TSYNC_TIMEBASECONFIGURATION_H_

#include <chrono>

#include "ara/core/array.h"
#include "ara/core/instance_specifier.h"
#include "ara/core/map.h"
#include "ara/core/optional.h"
#include "ara/core/string.h"
#include "ara/core/string_view.h"
#include "internal/TsyncConfigTypes.h"

namespace ara {
namespace tsync {

struct TimeBaseConfigData {
    ara::core::String timebase_name;
    TsyncTimeDomainConfig timebase_config;
};

class TimeBaseConfiguration final {
   public:
    using iterator = ara::core::Map<ara::core::String, TimeBaseConfigData>::iterator;
    using const_iterator = ara::core::Map<ara::core::String, TimeBaseConfigData>::const_iterator;


    ~TimeBaseConfiguration() = default;
    TimeBaseConfiguration(const TimeBaseConfiguration&) = delete;
    TimeBaseConfiguration& operator=(const TimeBaseConfiguration&) = delete;
    TimeBaseConfiguration(TimeBaseConfiguration&&) = delete;
    TimeBaseConfiguration& operator=(TimeBaseConfiguration&&) = delete;

    static TimeBaseConfiguration& GetInstance() noexcept;
    void AddConfigData(const TimeBaseConfigData& config_data) noexcept;
    ara::core::Optional<TimeBaseConfigData> GetConfigData(
        const ara::core::InstanceSpecifier& instance_specifier) const noexcept;
    ara::core::Optional<TimeBaseConfigData> GetConfigData(ara::core::StringView name) const noexcept;
    void Clear();
    iterator begin();
    const_iterator cbegin() const;
    iterator end();
    const_iterator cend() const;
    std::size_t size() const;

   private:
    TimeBaseConfiguration() noexcept = default;

   private:
    ara::core::Map<ara::core::String, TimeBaseConfigData> configurations_;
};

}  // namespace tsync
}  // namespace ara

#endif  // ARA_TSYNC_TIMEBASECONFIGURATION_H_
