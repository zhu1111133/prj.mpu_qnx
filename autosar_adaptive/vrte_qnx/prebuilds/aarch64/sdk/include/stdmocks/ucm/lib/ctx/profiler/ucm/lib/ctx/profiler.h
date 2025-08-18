// =============================================================================
//  C O P Y R I G H T
// -----------------------------------------------------------------------------
//  Copyright (c) 2024 by ETAS GmbH. All rights reserved.
//
//  This file is property of ETAS GmbH.
//  Any unauthorized copy, use or distribution is an offensive act
//  against international law and may be prosecuted under federal law.
//  Its content is company confidential.
// =============================================================================

/// @file         tests/VRTE_UT/stdmocks/ucm/lib/ctx/Profiler/ucm/lib/ctx/Profilerr.h
/// @brief
/// @copyright    ETAS GmbH 2024
/// @author       Vesselin Mladenov
/// @version
/// @remarks

#ifndef UCM_PLATFORM__UCM_LIB_CTX__ProfilerR_H_
#define UCM_PLATFORM__UCM_LIB_CTX__ProfilerR_H_

#include <thread>
#include <functional>

#include "ucm/lib/ctx/types.h"
#include "ucm/lib/ctx/points.h"

#include "ucm/mock/sequence.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace ctx {

class Profiler final : virtual protected ucm::mock::Sequence
{
public:
    using PointId  = GenericType<PointIdType,  std::uint32_t>;
    using TransId  = GenericType<TransIdType,  std::uint32_t>;
    using GroupId  = GenericType<GroupIdType,  std::uint32_t>;
    using UContext = GenericType<UContextType, std::uint32_t>;
    using Facility = GenericType<FacilityType, std::uint32_t>;

    struct Data
    {
        PointId  point_id_{};
        TransId  trans_id_{};
        GroupId  group_id_{};
        UContext ucontext_{};
        Facility facility_{};
    };

    using callback_f = std::function<void(const Data& curr, const Data& prev)>;

    static void callback_set(callback_f&&, callback_f&&) noexcept {}

    static const Data& get() noexcept
    {
        static Data data_{};
        return data_;
    }

    const Data& prev() const noexcept { return get(); }
    const Data& curr() const noexcept { return get(); }

    explicit Profiler(PointId, TransId, GroupId, UContext, Facility) noexcept {}

    explicit Profiler(PointId, UContext, Facility) noexcept {}

    explicit Profiler(PointId, Facility) noexcept {}

    Profiler(Profiler&&)      = delete;
    Profiler(const Profiler&) = delete;

    Profiler& operator=(Profiler&&)      = delete;
    Profiler& operator=(const Profiler&) = delete;

    ~Profiler() = default;

private:
    Data data_{};
};

}  // namespace ctx
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCM_PLATFORM__UCM_LIB_CTX__ProfilerR_H_
