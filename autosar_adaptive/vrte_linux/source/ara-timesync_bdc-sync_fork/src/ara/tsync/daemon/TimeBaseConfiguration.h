// =============================================================================
//  C O P Y R I G H T
// -----------------------------------------------------------------------------
//  Copyright (c) 2021 by Robert Bosch GmbH. All rights reserved.
//
//  This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
//  distribution is an offensive act against international law and may be
//  prosecuted under federal law. Its content is company confidential.
// =============================================================================
#ifndef ARA_TSYNC_TIMEBASECONFIGURATION_H_
#define ARA_TSYNC_TIMEBASECONFIGURATION_H_

#include <chrono>

#include "ara/core/array.h"
#include "ara/core/instance_specifier.h"
#include "ara/core/map.h"
#include "ara/core/string.h"
#include "ara/core/string_view.h"

namespace ara {
namespace tsync {

struct TimeBaseConfigData {
    enum class TimeBaseType : std::uint8_t { Synchronized, Offset };
    ara::core::String name;
    std::uint16_t id = 0;
    TimeBaseType type = TimeBaseType::Synchronized;
    ara::core::String referenced_timebase_name;
};

class TimeBaseConfiguration final {
   public:
    ~TimeBaseConfiguration() = default;
    TimeBaseConfiguration(const TimeBaseConfiguration&) = delete;
    TimeBaseConfiguration& operator=(const TimeBaseConfiguration&) = delete;
    TimeBaseConfiguration(TimeBaseConfiguration&&) = delete;
    TimeBaseConfiguration& operator=(TimeBaseConfiguration&&) = delete;

    static TimeBaseConfiguration& GetInstance() noexcept;
    void AddConfigData(const TimeBaseConfigData& configData) noexcept;
    const TimeBaseConfigData& GetConfigData(const ara::core::InstanceSpecifier& instanceSpecifier) const noexcept;
    const TimeBaseConfigData& GetConfigData(ara::core::StringView name) const noexcept;
    using iterator = ara::core::Map<ara::core::String, TimeBaseConfigData>::iterator;
    using const_iterator = ara::core::Map<ara::core::String, TimeBaseConfigData>::const_iterator;
    iterator begin();
    const_iterator cbegin() const;
    iterator end();
    const_iterator cend() const;
    std::size_t size() const;

   private:
    TimeBaseConfiguration() noexcept = default;

   private:
    ara::core::Map<ara::core::String, TimeBaseConfigData> _configurations;
};

}  // namespace tsync
}  // namespace ara

#endif  // ARA_TSYNC_TIMEBASECONFIGURATION_H_
