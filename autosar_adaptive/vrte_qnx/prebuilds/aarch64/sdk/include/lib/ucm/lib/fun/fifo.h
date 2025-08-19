//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2023 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file         ucm/lib/fun/fifo.h
/// @brief
/// @copyright    Robert Bosch GmbH 2023
/// @author       Vesselin Mladenov
/// @version
/// @remarks
/// @ingroup bosch_vrte_ucm_lib_fun

#ifndef UCM_AAP_LIBRARY__UCM_LIB_FUN__FIFO_H_
#define UCM_AAP_LIBRARY__UCM_LIB_FUN__FIFO_H_

#include <array>
#include <type_traits>

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

#include "ucm/lib/fun/vector.h"

/// @addtogroup bosch_vrte_ucm_lib_fun
/// @{

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace fun {

/// @class FIFO fifo.h ucm/lib/fun/fifo.h
/// @ingroup bosch_vrte_ucm_lib_fun
/// @brief Implementation of FIFO algorithm.
///
class FIFO final
{
#if defined(UCMS_GTEST_SOURCES)
    FRIEND_TEST(Test__ucm_lib_fun__FIFO, CTor);
    FRIEND_TEST(Test__ucm_lib_fun__FIFO, add);
    FRIEND_TEST(Test__ucm_lib_fun__FIFO, del);
#endif

public:
    using value_type = std::size_t;

    explicit FIFO(value_type size) noexcept;

    explicit FIFO(value_type size, value_type init) noexcept;

    // RULECHECKER_comment(1, 2, check_incomplete_data_member_construction, "AZB-57333 - The default constructor member initialization is not required.", false);
    FIFO(FIFO&&) noexcept      = default;
    FIFO(const FIFO&) noexcept = default;

    FIFO& operator=(FIFO&&) noexcept      = default;
    FIFO& operator=(const FIFO&) noexcept = default;

    ~FIFO() = default;

    /// @brief Read accessor for the FIFO size.
    value_type size() const noexcept;

    /// @brief Read accessor for the FIFO fill.
    value_type fill() const noexcept;

    /// @brief Read accessor for the FIFO read position.
    value_type rpos() const noexcept;

    /// @brief Read accessor for the FIFO write position.
    value_type wpos() const noexcept;

    /// @brief Update indices for adding an item to the FIFO.
    ///
    /// @return true if 0 < fill_ < size_
    /// @return false if the item cannot be added to the FIFO.
    bool add() noexcept;

    /// @brief Update indices for deleting an item from the FIFO.
    ///
    /// @return true if fill_ > 0
    /// @return false if the item cannot be deleted from the FIFO.
    bool del() noexcept;

private:
    value_type size_;      // maximum size of the list_
    value_type fill_{0U};  // current size of the list_
    value_type rpos_{0U};  // Current read position in the list_
    value_type wpos_{0U};  // Current write position in the list_
};

inline FIFO::value_type FIFO::size() const noexcept
{
    return size_;
}

inline FIFO::value_type FIFO::fill() const noexcept
{
    return fill_;
}

inline FIFO::value_type FIFO::rpos() const noexcept
{
    return rpos_;
}

inline FIFO::value_type FIFO::wpos() const noexcept
{
    return wpos_;
}

}  // namespace fun
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

/// @}

#endif  // UCM_AAP_LIBRARY__UCM_LIB_FUN__FIFO_H_
