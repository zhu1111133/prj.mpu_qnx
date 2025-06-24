//==============================================================================
// C O P Y R I G H T
//------------------------------------------------------------------------------
// Copyright (c) 2024 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH and ETAS GmbH.
// Any unauthorized copy, use or distribution is an offensive act
// against international law and may be prosecuted under federal law.
// Its content is company confidential.
//==============================================================================

/// @file         ucm/lib/utl/update_counter.h
/// @brief
/// @copyright    Robert Bosch GmbH and ETAS GmbH 2024
/// @author       Ashwin Kumar K VR
/// @version
/// @remarks

#ifndef UCM_AAP_LIBRARY__UCM_LIB_UTL__PROCESSING_COUNTER_H_
#define UCM_AAP_LIBRARY__UCM_LIB_UTL__PROCESSING_COUNTER_H_

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

#include "ucm/lib/types.h"
#include "ucm/lib/utl/observer_subject.h"
#include "ucm/lib/utl/counter_pair.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace utl {

class UpdateCounter final
{
#if defined(UCMS_GTEST_SOURCES)
    FRIEND_TEST(Test_ucm_lib_utl_Update_counter, revert1);
    FRIEND_TEST(Test_ucm_lib_utl_Update_counter, revert2);
#endif

public:
    using CounterPair = utl::CounterPair<usize_type>;
    // Constructor that takes initial maximum values for items, bytes, and blocks
    explicit UpdateCounter(usize_type max_items_ini,
                               usize_type max_bytes_ini,
                               usize_type max_blocks_ini) noexcept;

    // Copy and move constructors and assignment operators are deleted
    UpdateCounter(UpdateCounter&&)                 = delete;
    UpdateCounter(UpdateCounter const&)            = delete;
    UpdateCounter& operator=(UpdateCounter&&)      = delete;
    UpdateCounter& operator=(UpdateCounter const&) = delete;

    // Default destructor
    ~UpdateCounter() = default;

    // Nested class used to revert the counter to a previous state
    class Revert final
    {
#if defined(UCMS_GTEST_SOURCES)
        FRIEND_TEST(Test_ucm_lib_utl_Update_counter, revert1);
        FRIEND_TEST(Test_ucm_lib_utl_Update_counter, revert2);
#endif

    public:
        // Constructor that takes a pointer to the counter pair
        Revert(CounterPair* cntpair) noexcept;

        // Copy and move constructors and assignment operators are defaulted
        //Revert(Revert&)                  = default;

        // RULECHECKER_comment(1, 2, check_incomplete_data_member_construction, "AZB-57333 - The default constructor member initialization is not required.", false);
        Revert(Revert&&)                 = default;
        Revert(Revert const&)            = default;
        Revert& operator=(Revert&)       = default;
        Revert& operator=(Revert&&)      = default;
        Revert& operator=(const Revert&) = default;

        // Default destructor
        ~Revert();

        // Commit the changes to the counter pair
        void commit() noexcept;

    private:
        CounterPair* cntpair_;
        CounterPair revcntpair{0, 0, 0};
    };

    // Update the counter values by adding to the maximum values
    bool update_addmax(std::size_t items, std::size_t bytes,
                       std::size_t blocks) noexcept;

    // Update the counter values by adding to the current values
    bool update_addcurr(std::size_t items, std::size_t bytes,
                        std::size_t blocks) noexcept;

    // Update the counter values by setting the maximum values
    bool update_setmax(std::size_t items, std::size_t bytes,
                       std::size_t blocks) noexcept;

    // Update the counter values by setting the current values
    bool update_setcurr(std::size_t items, std::size_t bytes,
                        std::size_t blocks) noexcept;

    // Get the progress in bytes
    unsigned progress_bytes() noexcept;

    // Get the current counter values for items, bytes, and blocks
    std::tuple<std::size_t, std::size_t, std::size_t>
    current_counter_all() noexcept;

    // Get the maximum counter values for items, bytes, and blocks
    std::tuple<std::size_t, std::size_t, std::size_t>
    max_counter_all() noexcept;

    utl::ObserverSubject<CounterPair>& getobserver() noexcept;

    const utl::ObserverSubject<CounterPair>& getobserver() const noexcept;

    void
    log_values(const fun::string& prefix, bool predicate = true) const noexcept;

    bool check_start() const noexcept;

private:
    // Private member variable of type ObserverSubject used to notify observers of changes to the counter values
    utl::ObserverSubject<CounterPair> count_observer_;
};

}  // namespace utl
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCM_AAP_LIBRARY__UCM_LIB_UTL__PROCESSING_COUNTER_H_
