// =============================================================================
//  C O P Y R I G H T
// -----------------------------------------------------------------------------
//  Copyright (c) 2021-2022 by Robert Bosch GmbH. All rights reserved.
//
//  This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
//  distribution is an offensive act against international law and may be
//  prosecuted under federal law. Its content is company confidential.
// =============================================================================

#ifndef ARA_TSYNC_INTERNAL_TSYNCIDMAPPINGSHANDLER_H_
#define ARA_TSYNC_INTERNAL_TSYNCIDMAPPINGSHANDLER_H_

#include "ara/core/array.h"
#include "ara/core/optional.h"
#include "ara/core/string_view.h"
#include "bosch/vrte/tsync/tsync_ptp_lib_types.h"

namespace ara {
namespace tsync {
class TsyncIdMappingsHandler final {
   public:
    static constexpr uint32_t MAX_IDENTIFIERS = 16;
    TsyncIdMappingsHandler() = default;
    TsyncIdMappingsHandler(const TsyncIdMappingsHandler&) = delete;
    TsyncIdMappingsHandler(TsyncIdMappingsHandler&&);
    TsyncIdMappingsHandler& operator=(const TsyncIdMappingsHandler&) = delete;
    TsyncIdMappingsHandler& operator=(TsyncIdMappingsHandler&&);
    ~TsyncIdMappingsHandler();

    bool AddMapping(uint32_t tbId, ara::core::StringView tbName) noexcept;
    ara::core::Optional<uint32_t> GetTimeBaseId(ara::core::StringView tbName) noexcept;
    ara::core::Optional<ara::core::StringView> GetTimeBaseName(uint32_t tbId) noexcept;
    bool CommitMappingsToSharedMemory() noexcept;
    void UnlinkSharedMemory() noexcept;

    std::size_t size() const noexcept {
        return num_mappings_;
    }

   private:
    void PrepareSharedMemoryRead() noexcept;
    void UnmapSharedMemory() noexcept;

   private:
    ara::core::Array<TSync_TimeBaseIdentifierMappingType, MAX_IDENTIFIERS> id_mappings_;
    std::size_t num_mappings_ = 0;
    TSync_TimeBaseIdentifierMappingLayoutType* shared_mem_ = nullptr;
};

}  // namespace tsync
}  // namespace ara

#endif  // ARA_TSYNC_INTERNAL_TSYNCIDMAPPINGSHANDLER_H_
