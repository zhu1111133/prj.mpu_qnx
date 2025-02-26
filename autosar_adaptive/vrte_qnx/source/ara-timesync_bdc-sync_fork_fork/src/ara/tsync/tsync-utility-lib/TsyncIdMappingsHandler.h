// =============================================================================
//  C O P Y R I G H T
// -----------------------------------------------------------------------------
// (c) [2021-2024] by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
// =============================================================================
#ifndef ARA_TSYNC_INTERNAL_TSYNCIDMAPPINGSHANDLER_H_
#define ARA_TSYNC_INTERNAL_TSYNCIDMAPPINGSHANDLER_H_

#include <ara/core/array.h>
#include <ara/core/optional.h>
#include <ara/core/string_view.h>

#include "ITimeBaseWriter.h"
#include "TimeBaseWriterFactory.h"
#include "ITimeBaseReader.h"
#include "TimeBaseReaderFactory.h"
#include "bosch/vrte/tsync/tsync-ptp-lib/tsync_ptp_lib_types.h"

#include <unordered_map>
#include <utility>
#include <string>

// this specialization allows us to use ara::core::StringView
// as a key in std::unordered_map
template<>
struct std::hash<ara::core::StringView> {
    std::size_t operator()(const ara::core::StringView& sv) const noexcept {
        // not really a hash algo!
        std::size_t result = 0;
        uint32_t idx = 1;
        for(auto c : sv) {
            result += ((unsigned)c) * idx++;
        }

        return result;
    }
};


namespace ara {
namespace tsync {

class TsyncIdMappingsHandler final {
   public:
    // domain id / domain name
    using TimeDomainMapping=std::pair<uint32_t, ara::core::StringView>;
    // consumer name / domain mapping
    using TimeConsumerToTimeDomainMapping = std::pair<ara::core::StringView, TimeDomainMapping>;
    // provider name / domain mapping
    using TimeProviderToTimeDomainMapping = TimeConsumerToTimeDomainMapping;
    using iterator = std::unordered_map<TimeDomainMapping::first_type, TimeDomainMapping::second_type>::iterator;
    using const_iterator = std::unordered_map<TimeDomainMapping::first_type, TimeDomainMapping::second_type>::const_iterator;

    TsyncIdMappingsHandler() = default;
    TsyncIdMappingsHandler(const TsyncIdMappingsHandler&) = delete;
    TsyncIdMappingsHandler(TsyncIdMappingsHandler&&);
    TsyncIdMappingsHandler& operator=(const TsyncIdMappingsHandler&) = delete;
    TsyncIdMappingsHandler& operator=(TsyncIdMappingsHandler&&);
    ~TsyncIdMappingsHandler() = default;

    // timedomain mappings
    bool AddDomainMapping(uint32_t domain_id, ara::core::StringView domain_name) noexcept;
    bool AddDomainMapping(const TimeDomainMapping& mapping) noexcept;
    ara::core::Optional<uint32_t> GetDomainId(ara::core::StringView domain_name) noexcept;
    ara::core::Optional<ara::core::StringView> GetDomainName(uint32_t domain_id) noexcept;

    // consumer to timedomain mappings
    bool AddConsumerToDomain(ara::core::StringView domain_name, ara::core::StringView consumer_name) noexcept;
    bool AddConsumerToDomain(uint32_t domain_id, ara::core::StringView consumer_name) noexcept;

    ara::core::Optional<ara::core::StringView> GetDomainNameForConsumer(ara::core::StringView consumer_name);
    ara::core::Optional<uint32_t> GetDomainIdForConsumer(ara::core::StringView consumer_name);


    // provider to timedomain mappings (max 1 provider per domain)
    bool AddProviderToDomain(ara::core::StringView domain_name, ara::core::StringView provider_name) noexcept;
    bool AddProviderToDomain(uint32_t domain_id, ara::core::StringView provider_name) noexcept;
    ara::core::Optional<ara::core::StringView> GetProviderForDomain(ara::core::StringView domain_name) noexcept;
    ara::core::Optional<ara::core::StringView> GetProviderForDomain(uint32_t domain_id) noexcept;
    ara::core::Optional<ara::core::StringView> GetDomainNameForProvider(ara::core::StringView provider_name);
    ara::core::Optional<uint32_t> GetDomainIdForProvider(ara::core::StringView provider_name);

    bool IsEmpty() {
        return time_domains_.empty();
    }

    iterator begin() noexcept;
    const_iterator cbegin() const noexcept;
    iterator end() noexcept;
    const_iterator cend() const noexcept;

    void Clear();

    // persistency    
    bool CommitMappingsToSharedMemory() noexcept;
    bool DoSharedMemoryRead() noexcept;

    // Debug
    void DumpMappings() const;

   private:
    // TODO: use safe memory allocator (maybe)
    std::unordered_map<TimeDomainMapping::first_type, TimeDomainMapping::second_type> time_domains_;
    std::unordered_map<TimeConsumerToTimeDomainMapping::first_type, TimeConsumerToTimeDomainMapping::second_type> consumer_to_time_domain_mappings_;
    std::unordered_map<TimeProviderToTimeDomainMapping::first_type, TimeProviderToTimeDomainMapping::second_type> provider_to_time_domain_mappings_;

    TimeBaseWriterFactory::PointerType writer_;
    TimeBaseReaderFactory::PointerType reader_;
};

}  // namespace tsync
}  // namespace ara

#endif  // ARA_TSYNC_INTERNAL_TSYNCIDMAPPINGSHANDLER_H_
