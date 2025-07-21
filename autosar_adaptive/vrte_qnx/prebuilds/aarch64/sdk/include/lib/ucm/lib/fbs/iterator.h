//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2024 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file         ucm/lib/fbs/iterator.h
/// @brief
/// @copyright    Robert Bosch GmbH and ETAS GmbH 2024
/// @author       Maurizio Lanza
/// @version
/// @remarks
/// @ingroup      bosch_vrte_ucm_lib_fbs

#ifndef UCMS_PLATFORM__UCM_LIB_FBS__ITERATOR_H_
#define UCMS_PLATFORM__UCM_LIB_FBS__ITERATOR_H_

#include "ucm/lib/fun/vector.h"
#include <memory>
#include <iterator>
#include <cstddef>

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

// RULECHECKER_comment(1, 4, check_pragma_usage, "AZB-59047 - suppressed warnings from other FCs", false);
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Weffc++"
#include <flatbuffers/flatbuffers.h>
#pragma GCC diagnostic pop

/// @addtogroup bosch_vrte_ucm_lib_fbs
/// @{

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace fbs {

/// @brief iterator from flatbuffers vector iterator
/// @tparam S Flatbuffers source type
/// @tparam D Model destination type
template <typename S, typename D>
class Iterator final
{
#if defined(UCMS_GTEST_SOURCES)
    FRIEND_TEST(Test_ucm_lib_fbs__Iterator, CTor);
    FRIEND_TEST(Test_ucm_lib_fbs__Iterator, OperP);
    FRIEND_TEST(Test_ucm_lib_fbs__Iterator, OperM);
    FRIEND_TEST(Test_ucm_lib_fbs__Iterator, OperPP);
    FRIEND_TEST(Test_ucm_lib_fbs__Iterator, OperMM);
    FRIEND_TEST(Test_ucm_lib_fbs__Iterator, PPOper);
    FRIEND_TEST(Test_ucm_lib_fbs__Iterator, MMOper);
#endif

public:
    using value_type        = D;
    using difference_type   = std::ptrdiff_t;
    using iterator_category = std::bidirectional_iterator_tag;

    /// Construct iterator from flatbuffers vector iterator
    /// @param src
    explicit Iterator(const flatbuffers::Vector<flatbuffers::Offset<S>>* src)
        : src_iter_cur_{}
    {
        if (src != nullptr) {
            src_iter_cur_ = src->begin();
        }
    }

    ///@brief Get value of the iterator
    value_type operator*() const { return D{*(*src_iter_cur_)}; }

    ///@brief Equality comparator
    bool operator==(const Iterator& rhs) const noexcept
    {
        return (this->src_iter_cur_ == rhs.src_iter_cur_);
    }

    ///@brief Dis-Equality comparator
    bool operator!=(const Iterator& rhs) const noexcept
    {
        return (this->src_iter_cur_ != rhs.src_iter_cur_);
    }

    ///@brief Minor comparator
    bool operator<(const Iterator& rhs) const noexcept
    {
        return (this->src_iter_cur_ < rhs.src_iter_cur_);
    }

    ///@brief Increment operator
    Iterator& operator++() noexcept
    {
        ++src_iter_cur_;
        return *this;
    }

    ///@brief Decrement operator
    Iterator& operator--() noexcept
    {
        --src_iter_cur_;
        return *this;
    }

    ///@brief Increment operator post
    Iterator operator++(int) noexcept
    {
        Iterator tmp{*this};
        ++src_iter_cur_;
        return tmp;
    }

    ///@brief Decrement operator post
    Iterator operator--(int) noexcept
    {
        Iterator tmp{*this};
        --src_iter_cur_;
        return tmp;
    }

    ///@brief Offset increment operator
    Iterator operator+(flatbuffers::uoffset_t off) noexcept
    {
        src_iter_cur_ += off;
        return *this;
    }

    ///@brief Offset decrement operator
    Iterator operator-(flatbuffers::uoffset_t off) noexcept
    {
        src_iter_cur_ -= off;
        return *this;
    }

private:
    flatbuffers::VectorIterator<flatbuffers::Offset<S>, const S*> src_iter_cur_;
};

/// @}

}  // namespace fbs
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCMS_PLATFORM__UCM_LIB_FBS__ITERATOR_H_
