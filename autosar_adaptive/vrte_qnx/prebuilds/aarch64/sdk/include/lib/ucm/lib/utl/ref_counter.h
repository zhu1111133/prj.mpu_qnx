//==============================================================================
// C O P Y R I G H T
//------------------------------------------------------------------------------
// Copyright (c) 2023 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH and ETAS GmbH.
// Any unauthorized copy, use or distribution is an offensive act
// against international law and may be prosecuted under federal law.
// Its content is company confidential.
//==============================================================================

/// @file         ucm/lib/utl/ref_counter.h
/// @brief
/// @copyright    Robert Bosch GmbH and ETAS GmbH 2023
/// @author       Vesselin Mladenov
/// @version
/// @remarks

#ifndef UCM_AAP_LIBRARY_LIB_UTL_REF_COUNTER_H_
#define UCM_AAP_LIBRARY_LIB_UTL_REF_COUNTER_H_

#include <atomic>

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace utl {

class RefCounter final
{
#if defined(UCMS_GTEST_SOURCES)
    FRIEND_TEST(Test_ucm_lib_utl_RefCounter, CTor);
    FRIEND_TEST(Test_ucm_lib_utl_RefCounter, Acquire);
#endif

public:
    struct Ref final
    {
#if defined(UCMS_GTEST_SOURCES)
        FRIEND_TEST(Test_ucm_lib_utl_Ref, CTor);
        FRIEND_TEST(Test_ucm_lib_utl_RefCounter, CTor);
        FRIEND_TEST(Test_ucm_lib_utl_RefCounter, Acquire);
#endif
        explicit Ref(std::atomic_uint& counter) noexcept;
        // RULECHECKER_comment(1, 1, check_incomplete_data_member_construction, "AZB-57333 - The default constructor member initialization is not required.", false);
        Ref(Ref&&)                 = default;
        Ref(Ref const&)            = delete;

        Ref& operator=(Ref&&)      = delete;
        Ref& operator=(Ref const&) = delete;

        ~Ref();

    private:
        std::atomic_uint& refcnt_;
    };

    explicit RefCounter()                    = default;

    RefCounter(RefCounter&&)                 = delete;
    RefCounter(RefCounter const&)            = delete;

    RefCounter& operator=(RefCounter&&)      = delete;
    RefCounter& operator=(RefCounter const&) = delete;

    ~RefCounter()                            = default;

    Ref acquire() noexcept;

private:
    std::atomic_uint counter_{0};
};

}  // namespace utl
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCM_AAP_LIBRARY_LIB_UTL_REF_COUNTER_H_
