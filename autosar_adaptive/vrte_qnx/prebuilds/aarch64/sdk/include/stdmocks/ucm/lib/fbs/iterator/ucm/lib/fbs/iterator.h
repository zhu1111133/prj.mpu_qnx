//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2023 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file         ucm/lib/fbs/iterator.h
/// @brief
/// @copyright    Robert Bosch GmbH 2023
/// @author       Maurizio Lanza
/// @version
/// @remarks

#ifndef UCMS_PLATFORM__UCM_LIB_FBS__ITERATOR_H_
#define UCMS_PLATFORM__UCM_LIB_FBS__ITERATOR_H_

#include "ucm/lib/fun/vector.h"
#include <memory>
#include <iterator>
#include <cstddef>

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Weffc++"
#include "flatbuffers/flatbuffers.h"
#pragma GCC diagnostic pop

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace fbs {

template <typename S, typename D>
class Iterator final
{
public:
    using value_type        = D;
    using difference_type   = std::ptrdiff_t;
    using iterator_category = std::bidirectional_iterator_tag;

    explicit Iterator(const flatbuffers::Vector<flatbuffers::Offset<S>>* src)
        : src_iter_cur_{}
    {
        if (src != nullptr) {
            src_iter_cur_ = src->begin();
        }
    }

    value_type operator*() const { return D{*(*src_iter_cur_)}; }

    bool operator==(const Iterator& rhs) const noexcept
    {
        return (this->src_iter_cur_ == rhs.src_iter_cur_);
    }

    bool operator!=(const Iterator& rhs) const noexcept
    {
        return (this->src_iter_cur_ != rhs.src_iter_cur_);
    }

    bool operator<(const Iterator& rhs) const noexcept
    {
        return (this->src_iter_cur_ < rhs.src_iter_cur_);
    }

    Iterator& operator++() noexcept
    {
        ++src_iter_cur_;
        return *this;
    };

    Iterator& operator--() noexcept
    {
        --src_iter_cur_;
        return *this;
    };

    Iterator operator++(int) noexcept
    {
        Iterator tmp = *this;
        ++src_iter_cur_;
        return tmp;
    };

    Iterator operator--(int) noexcept
    {
        Iterator tmp = *this;
        --src_iter_cur_;
        return tmp;
    };

    Iterator operator+(flatbuffers::uoffset_t off) noexcept
    {
        src_iter_cur_ += off;
        return *this;
    }

    Iterator operator-(flatbuffers::uoffset_t off) noexcept
    {
        src_iter_cur_ -= off;
        return *this;
    }

private:
    flatbuffers::VectorIterator<flatbuffers::Offset<S>, const S*> src_iter_cur_;
};

}  // namespace fbs
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCMS_PLATFORM__UCM_LIB_FBS__ITERATOR_H_
