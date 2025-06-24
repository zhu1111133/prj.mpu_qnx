//==============================================================================
// C O P Y R I G H T
//------------------------------------------------------------------------------
// Copyright (c) 2023 by ETAS GmbH. All rights reserved.
//
// This file is property of ETAS GmbH.
// Any unauthorized copy, use or distribution is an offensive act
// against international law and may be prosecuted under federal law.
// Its content is company confidential.
//==============================================================================

/// @file         ucm/lib/fun/lifo.h
/// @brief
/// @copyright    ETAS GmbH 2023
/// @author       Vesselin Mladenov
/// @version
/// @remarks
/// @ingroup bosch_vrte_ucm_lib_fun

#ifndef UCMS_PLATFORM__UCM_LIB_FUN__LIFO_H_
#define UCMS_PLATFORM__UCM_LIB_FUN__LIFO_H_

#include <cstddef>
#include <cstdint>

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

/// @addtogroup bosch_vrte_ucm_lib_fun
/// @{

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace fun {

/// @class LIFO lifo.h ucm/lib/fun/lifo.h
/// @ingroup bosch_vrte_ucm_lib_fun
/// @brief Implementation of LIFO algorithm.
///
class LIFO final
{
#if defined(UCMS_GTEST_SOURCES)
    FRIEND_TEST(TestUT__ucm_lib_fun__LIFO, ctor);
    FRIEND_TEST(TestUT__ucm_lib_fun__LIFO, add1);
    FRIEND_TEST(TestUT__ucm_lib_fun__LIFO, add2);
    FRIEND_TEST(TestUT__ucm_lib_fun__LIFO, del1);
    FRIEND_TEST(TestUT__ucm_lib_fun__LIFO, del2);
#endif

public:
    using value_type = std::size_t;

    explicit LIFO(value_type size) noexcept;

    explicit LIFO(value_type size, value_type init) noexcept;

    // RULECHECKER_comment(1, 2, check_incomplete_data_member_construction, "AZB-57333 - The default constructor member initialization is not required.", false);
    LIFO(LIFO&&) noexcept      = default;
    LIFO(const LIFO&) noexcept = default;

    // RULECHECKER_comment(1, 2, check_incomplete_data_member_construction, "AZB-57333 - The default constructor member initialization is not required.", false);
    LIFO& operator=(LIFO&&) noexcept      = default;
    LIFO& operator=(const LIFO&) noexcept = default;

    ~LIFO() = default;

    /// @brief Read accessor for the LIFO size.
    value_type size() const noexcept;

    /// @brief Read accessor for the LIFO fill.
    value_type fill() const noexcept;

    /// @brief Read accessor for the LIFO read position.
    value_type rpos() const noexcept;

    /// @brief Read accessor for the LIFO write position.
    value_type wpos() const noexcept;

    /// @brief Update indices for adding an item to the LIFO.
    ///
    /// @return true if 0 < fill_ < size_
    /// @return false if the item cannot be added to the LIFO.
    bool add() noexcept;

    /// @brief Update indices for deleting an item from the LIFO.
    ///
    /// @return true if fill_ > 0
    /// @return false if the item cannot be deleted from the LIFO.
    bool del() noexcept;

private:
    value_type size_;      ///< maximum size of the LIFO
    value_type fill_{0U};  ///< current size of the LIFO
};

inline LIFO::value_type LIFO::size() const noexcept
{
    return size_;
}

inline LIFO::value_type LIFO::fill() const noexcept
{
    return fill_;
}

inline LIFO::value_type LIFO::rpos() const noexcept
{
    return fill_ == 0U ? fill_ : fill_ - 1U;
}

inline LIFO::value_type LIFO::wpos() const noexcept
{
    return fill_;
}

}  // namespace fun
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

/// @}

#endif  // UCMS_PLATFORM__UCM_LIB_FUN__LIFO_H_
