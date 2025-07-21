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

/// @file         ucm/lib/ctx/profiler.h
/// @brief
/// @copyright    ETAS GmbH 2024
/// @author       Vesselin Mladenov
/// @version
/// @remarks

#ifndef UCM_PLATFORM__UCM_LIB_CTX__PROFILER_H_
#define UCM_PLATFORM__UCM_LIB_CTX__PROFILER_H_

#include <thread>
#include <cstdint>
#include <functional>

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

#include "ucm/lib/ctx/types.h"
#include "ucm/lib/ctx/points.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace ctx {

class Profiler final
{
#if defined(UCMS_GTEST_SOURCES)
    FRIEND_TEST(TestUT__ucm_lib_ctx__Profile, Simple1);
    FRIEND_TEST(TestUT__ucm_lib_ctx__Profile, Simple2);
    FRIEND_TEST(TestUT__ucm_lib_ctx__Profile, Simple3);
#endif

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

    static void callback_set(callback_f&& on_entry,
                             callback_f&& on_leave) noexcept;

    static const Data& get() noexcept;

    const Data& prev() const noexcept;
    const Data& curr() const noexcept;

    explicit Profiler(PointId point_id,
                      TransId trans_id, GroupId  group_id,
                      UContext ucontext, Facility facility) noexcept;

    explicit Profiler(PointId point_id,
                      UContext ucontext, Facility facility) noexcept;

    explicit Profiler(PointId point_id,
                      Facility facility) noexcept;

    Profiler(Profiler&&)      = delete;
    Profiler(const Profiler&) = delete;

    Profiler& operator=(Profiler&&)      = delete;
    Profiler& operator=(const Profiler&) = delete;

    ~Profiler();

private:
    Data  prev_;
    Data& curr_;

private:
    static callback_f on_entry_f;
    static callback_f on_leave_f;
};

inline const Profiler::Data& Profiler::prev() const noexcept
{
    return prev_;
}

inline const Profiler::Data& Profiler::curr() const noexcept
{
    return curr_;
}

void on_profile_entry(const Profiler::Data* data) noexcept;
void on_profile_leave(const Profiler::Data* data) noexcept;

}  // namespace ctx
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCM_PLATFORM__UCM_LIB_CTX__PROFILE_H_
