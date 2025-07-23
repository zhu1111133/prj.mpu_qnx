//==============================================================================
// C O P Y R I G H T
//------------------------------------------------------------------------------
// Copyright (c) 2025 ETAS GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH and ETAS GmbH.
// Any unauthorized copy, use or distribution is an offensive act
// against international law and may be prosecuted under federal law.
// Its content is company confidential.
//==============================================================================

/// @file         ucm/lib/utl/guard_counter.h
/// @brief
/// @copyright    ETAS GmbH 2025
/// @author       Maurizio Lanza
/// @version
/// @remarks

#ifndef UCM_AAP_LIBRARY_LIB_UTL_GUARD_COUNTER_H_
#define UCM_AAP_LIBRARY_LIB_UTL_GUARD_COUNTER_H_

#include <mutex>
#include <type_traits>

#include "ucm/lib/utl/safe_value.h"

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace utl {

template <typename T, std::enable_if_t<std::is_integral<T>::value &&
                                           std::is_unsigned<T>::value,
                                       bool> = true>
class GuardCounter final
{
#if defined(UCMS_GTEST_SOURCES)
    FRIEND_TEST(Test_ucm_lib_utl_GuardCounter, CTor);
#endif

public:
    enum class CounterRes : std::uint8_t
    {
        Ok,
        Min,
        Max
    };

    explicit GuardCounter(T max) noexcept : cnt_{0, 0, max} {};

    GuardCounter(GuardCounter&&)      = delete;
    GuardCounter(GuardCounter const&) = delete;

    GuardCounter& operator=(GuardCounter&&)      = delete;
    GuardCounter& operator=(GuardCounter const&) = delete;

    ~GuardCounter() = default;

    CounterRes cnt_pp()
    {
        if (cnt_.cval_pp_safe(1U)) {
            return CounterRes::Ok;
        }
        return CounterRes::Max;
    }

    CounterRes cnt_mm()
    {
        if (cnt_.cval_mm_safe(1U)) {
            if (cnt_.cval() == 0U) {
                return CounterRes::Min;
            }
            return CounterRes::Ok;
        }
        return CounterRes::Min;
    }

    T cnt() { return cnt_.cval(); }

    T max() { return cnt_.vmax(); }

    void max(T val) { cnt_.vmax(val); }

private:
    SafeValue<T> cnt_;
};

}  // namespace utl
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCM_AAP_LIBRARY_LIB_UTL_GUARD_COUNTER_H_
