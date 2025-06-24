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

/// @file         ucm/lib/ppl/load_factor.h
/// @brief
/// @copyright    Robert Bosch GmbH and ETAS GmbH 2024
/// @author       Vesselin Mladenov
/// @version
/// @remarks
/// @ingroup bosch_vrte_ucm_lib_ppl

#ifndef UCMS_PLATFORM__UCM_LIB_PPL__LOAD_FACTOR_H_
#define UCMS_PLATFORM__UCM_LIB_PPL__LOAD_FACTOR_H_

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

#include "ucm/lib/utl/safe_value.h"
#include "ucm/lib/ppl/types.h"

/// @addtogroup bosch_vrte_ucm_lib_ppl
/// @{

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace ppl {

/// @class LoadFactor load_factor.h ucm/lib/ppl/load_factor.h
/// @ingroup bosch_vrte_ucm_lib_ppl
/// @brief Information about the load of the processing pipeline.
/// The class provides methods for tracking the PPL load in terms of Token
/// and ThreadEntry usage. It also issues verdicts if a given resource may be
/// acquired.
///
class LoadFactor
{
#if defined(UCMS_GTEST_SOURCES)
    FRIEND_TEST(TestUT__ucm_lib_ppl__LoadFactor, ctor);
    FRIEND_TEST(TestUT__ucm_lib_ppl__LoadFactor, acquire_token);
    FRIEND_TEST(TestUT__ucm_lib_ppl__LoadFactor, release_token);
    FRIEND_TEST(TestUT__ucm_lib_ppl__LoadFactor, revert);
    FRIEND_TEST(TestUT__ucm_lib_ppl__LoadFactor, acquire_thread);
    FRIEND_TEST(TestUT__ucm_lib_ppl__LoadFactor, release_thread);
#endif

    using counter_type = utl::SafeValue<cnt_type>;

public:
    /// @brief Adjust the PPL configuration as appropriate.
    static void adjust(Config& config) noexcept;

    /// @brief A class that can revert LoadFactor changes in RAII manner.
    class Revert final
    {
    public:
        /// @brief Construct the object with a pointer to the LoadFactor.
        Revert(LoadFactor* loadf) noexcept;
        // RULECHECKER_comment(1, 3, check_incomplete_data_member_construction, "AZB-57333 - The default constructor member initialization is not required.", false);
        Revert(Revert&)       = default;
        Revert(Revert&&)      = default;
        Revert(const Revert&) = default;

        Revert& operator=(Revert&)       = default;
        Revert& operator=(Revert&&)      = default;
        Revert& operator=(const Revert&) = default;

        ~Revert();

        /// @brief Prevent the destructor from revering the changes.
        void commit() noexcept;

    private:
        LoadFactor* loadf_{};
        cnt_type free_tokens_{0U};
        cnt_type free_threads_{0U};
        cnt_type tokens_per_thread_{0U};
    };

    /// @brief A structure for returning information about resources usage.
    struct Counters
    {
        cnt_type free_tokens_{};
        cnt_type busy_tokens_{};
        cnt_type free_threads_{};
        cnt_type busy_threads_{};
    };

    /// @brief Construct LoadFactor with given PPL config.
    explicit LoadFactor(const Config& config) noexcept;

    LoadFactor(LoadFactor&&)      = delete;
    LoadFactor(const LoadFactor&) = delete;

    LoadFactor& operator=(LoadFactor&&)      = delete;
    LoadFactor& operator=(const LoadFactor&) = delete;

    virtual ~LoadFactor() = default;

    /// @brief Return information about the current usage.
    Counters counters() const noexcept;

    /// @brief Return a reference to the PPL configuration.
    const Config& config() const noexcept;

    /// @brief Increase busy_threads_ and decrease free_threads_ atomically.
    /// @return true if a thread is acquired, false otherwise.
    bool acquire_thread() noexcept;

    /// @brief Increase the free_threads_ and decrease busy_threads_ atomically.
    /// @return true if a thread is released, false otherwise.
    void release_thread() noexcept;

    /// @brief Increase busy_tokens_ and decrease free_tokens_ atomically.
    /// @param[in,out] curtok The current token counter.
    /// @return true if a token is acquired, false otherwise.
    bool acquire_token() noexcept;

    /// @brief Increase the free_tokens_ and decrease busy_tokens_ atomically.
    /// @return true if a token is released, false otherwise.
    void release_token() noexcept;

    /// @brief Return the maximum number of Token objects a thread can hold.
    cnt_type tokens_per_thread() const noexcept;

private:
    /// @brief Update the resource acquisition limits.
    void update_limits() noexcept;

    /// @brief Decrease the number by 1of total available Token objects.
    bool free_tokens_mm() noexcept;

    /// @brief Increase the number by 1 of total available Token objects.
    bool free_tokens_pp() noexcept;

    /// @brief Decrease the number by 1 of total available ThreadEntry objects.
    bool free_threads_mm() noexcept;

    /// @brief Increase the number by 1 of total available ThreadEntry objects.
    bool free_threads_pp() noexcept;

    /// @brief Return the number of the free Token objects.
    cnt_type free_tokens() const noexcept;

    /// @brief Return the number of the busy Token objects.
    cnt_type busy_tokens() const noexcept;

    /// @brief Return the number of the free ThreadEntry objects.
    cnt_type free_threads() const noexcept;

    /// @brief Return the number of the busy ЕмиThreadEntry objects.
    cnt_type busy_threads() const noexcept;

private:
    const Config& config_;    ///< Reference to the PPL configuration
    cnt_type tokperthr_{0U};  ///< Maximum allowed Token objects per ThreadEntry
    counter_type tokens_;     ///< The number of free and busy Token objects
    counter_type threads_;  ///< The number of free and busy ThreadEntry objects
};

inline cnt_type LoadFactor::tokens_per_thread() const noexcept
{
    return tokperthr_;
}

inline const Config& LoadFactor::config() const noexcept
{
    return config_;
}

}  // namespace ppl
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

/// @}

#endif  // UCMS_PLATFORM__UCM_LIB_PPL__LOAD_FACTOR_H_
